#include "common.h"

static int compare_effort(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void met_task_line(char *out, size_t size, const Task *task) {
    snprintf(out, size,
             "TASK id=%s priority=%" PRId64 " effort=%" PRId64
             " deadline=%" PRId64 " category=%s score=%" PRId64,
             task->id, task->priority, task->effort, task->deadline,
             task->category, dom_score(task));
}

void met_rank_line(char *out, size_t size, int64_t position, const Task *task) {
    snprintf(out, size, "RANK %" PRId64 " id=%s score=%" PRId64
             " priority=%" PRId64 " deadline=%" PRId64,
             position, task->id, dom_score(task), task->priority, task->deadline);
}

void met_report_line(char *out, size_t size, const Registry *registry) {
    int64_t efforts[SCHED_MAX_TASKS];
    int64_t total = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t urgent = 0;
    int count = registry->count;
    int index;
    int best_index = 0;
    int best_count = 0;
    if (count == 0) {
        snprintf(out, size,
                 "REPORT count=0 total_effort=0 mean_effort=0 median_effort=0 "
                 "p90_effort=0 urgent=0 top_category=none");
        return;
    }
    for (index = 0; index < count; ++index) {
        efforts[index] = registry->tasks[index].effort;
        if (registry->tasks[index].deadline <= 7) {
            urgent++;
        }
    }
    qsort(efforts, (size_t)count, sizeof(int64_t), compare_effort);
    for (index = 0; index < count; ++index) {
        total += efforts[index];
    }
    median = efforts[count / 2];
    if (count % 2 == 0) {
        median = (efforts[count / 2 - 1] + median) / 2;
    }
    index = (9 * count) / 10;
    if (index > count - 1) {
        index = count - 1;
    }
    p90 = efforts[index];
    for (index = 0; index < count; ++index) {
        int other;
        int frequency = 0;
        for (other = 0; other < count; ++other) {
            if (strcmp(registry->tasks[index].category,
                       registry->tasks[other].category) == 0) {
                frequency++;
            }
        }
        if (frequency > best_count ||
            (frequency == best_count &&
             strcmp(registry->tasks[index].category,
                    registry->tasks[best_index].category) < 0)) {
            best_count = frequency;
            best_index = index;
        }
    }
    snprintf(out, size,
             "REPORT count=%d total_effort=%" PRId64 " mean_effort=%" PRId64
             " median_effort=%" PRId64 " p90_effort=%" PRId64
             " urgent=%" PRId64 " top_category=%s",
             count, total, total / count, median, p90, urgent,
             registry->tasks[best_index].category);
}
