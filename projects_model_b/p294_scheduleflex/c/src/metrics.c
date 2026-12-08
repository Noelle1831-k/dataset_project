#include "common.h"

static int compare_priorities(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

void met_format_task(const Task *task, char output[256]) {
    snprintf(output, 256,
             "TASK id=%s name=%s prio=%" PRId64 " dur=%" PRId64
             " deadline=%" PRId64 " status=%s start=%" PRId64
             " end=%" PRId64,
             task->id, task->name, task->prio, task->dur, task->deadline,
             dom_status(task), task->start, dom_end(task));
}

void met_report(const Registry *registry, char output[256]) {
    size_t index;
    int64_t count = (int64_t)reg_count(registry);
    int64_t scheduled = (int64_t)reg_scheduled_count(registry);
    int64_t prio_sum = 0;
    int64_t dur_sum = 0;
    int64_t planned = 0;
    int64_t *priorities = NULL;
    int64_t mean_bp = 0;
    int64_t dur_mean = 0;
    int64_t median = 0;
    int64_t p90 = 0;
    int64_t span = registry->window_end - registry->window_begin;
    int64_t util_bp = 0;
    if (count > 0) {
        priorities = (int64_t *)malloc((size_t)count * sizeof(int64_t));
        if (priorities == NULL) {
            count = 0;
            scheduled = 0;
        }
    }
    for (index = 0; index < (size_t)count; index++) {
        const Task *task = reg_at(registry, index);
        priorities[index] = task->prio;
        prio_sum += task->prio;
        dur_sum += task->dur;
        if (dom_scheduled(task)) {
            planned += task->dur;
        }
    }
    if (count > 0) {
        qsort(priorities, (size_t)count, sizeof(int64_t), compare_priorities);
        mean_bp = (prio_sum * 10000) / count;
        dur_mean = dur_sum / count;
        if (count % 2 == 1) {
            median = priorities[count / 2];
        } else {
            median = (priorities[count / 2 - 1] + priorities[count / 2]) / 2;
        }
        {
            int64_t rank = (9 * count + 9) / 10;
            int64_t position = rank - 1 > 0 ? rank - 1 : 0;
            p90 = priorities[position];
        }
    }
    if (span > 0) {
        util_bp = (planned * 10000) / span;
    }
    snprintf(output, 256,
             "REPORT count=%" PRId64 " scheduled=%" PRId64
             " unscheduled=%" PRId64 " prio_mean_bp=%" PRId64
             " dur_mean=%" PRId64 " median_prio=%" PRId64
             " p90_prio=%" PRId64 " planned=%" PRId64 " util_bp=%" PRId64,
             count, scheduled, count - scheduled, mean_bp, dur_mean, median,
             p90, planned, util_bp);
    free(priorities);
}
