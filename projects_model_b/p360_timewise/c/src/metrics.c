#include "common.h"

static int met_compare_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    return (first > second) - (first < second);
}

static int met_compare_i64(const void *left, const void *right) {
    int64_t first = *(const int64_t *)left;
    int64_t second = *(const int64_t *)right;
    return (first > second) - (first < second);
}

int64_t met_median_priority(const TaskRegistry *registry) {
    int values[TW_MAX_TASKS];
    int size = registry->count;
    if (size == 0) return 0;
    for (int index = 0; index < size; ++index) values[index] = registry->tasks[index].priority;
    qsort(values, (size_t)size, sizeof(int), met_compare_int);
    if (size % 2 == 1) return values[size / 2];
    return ((int64_t)values[size / 2 - 1] + values[size / 2]) / 2;
}

int64_t met_percentile90(const TaskRegistry *registry) {
    int64_t values[TW_MAX_TASKS];
    int size = registry->count;
    if (size == 0) return 0;
    for (int index = 0; index < size; ++index) values[index] = registry->tasks[index].estimate;
    qsort(values, (size_t)size, sizeof(int64_t), met_compare_i64);
    int rank = (9 * size + 9) / 10;
    return values[rank - 1];
}

void met_render_report(const TaskRegistry *registry, char *out, size_t size) {
    int64_t estimate = 0;
    int64_t spent = 0;
    int64_t priority_sum = 0;
    int64_t completion = 0;
    int64_t average = 0;
    reg_totals(registry, &estimate, &spent);
    for (int index = 0; index < registry->count; ++index) {
        priority_sum += registry->tasks[index].priority;
    }
    if (estimate > 0) completion = spent * 10000 / estimate;
    if (completion > 10000) completion = 10000;
    if (registry->count > 0) average = priority_sum * 10000 / registry->count;
    snprintf(out, size, "OK REPORT tasks=%d open=%d active=%d done=%d estimate=%" PRId64
             " spent=%" PRId64 " completion_bps=%" PRId64 " avg_priority_bps=%" PRId64
             " median_priority=%" PRId64 " p90_estimate=%" PRId64,
             registry->count, reg_count_status(registry, "OPEN"),
             reg_count_status(registry, "ACTIVE"), reg_count_status(registry, "DONE"),
             estimate, spent, completion, average, met_median_priority(registry),
             met_percentile90(registry));
}

void met_render_task(const Task *task, char *out, size_t size) {
    snprintf(out, size, "TASK id=%s title=%s priority=%d estimate=%" PRId64
             " spent=%" PRId64 " progress_bps=%" PRId64 " status=%s",
             task->id, task->title, task->priority, task->estimate, task->spent,
             dom_progress(task), dom_status(task));
}
