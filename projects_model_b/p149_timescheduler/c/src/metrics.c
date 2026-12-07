#include "common.h"

static int compare_priority(const void *left_raw, const void *right_raw) {
    int64_t left = *(const int64_t *)left_raw;
    int64_t right = *(const int64_t *)right_raw;
    return left < right ? -1 : (left > right ? 1 : 0);
}

static int64_t median_priority(int64_t *values, size_t count) {
    size_t middle = 0;
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), compare_priority);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t percentile90(int64_t *values, size_t count) {
    size_t rank = 0;
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), compare_priority);
    rank = (size_t)((9 * (int64_t)count + 9) / 10);
    return values[rank - 1];
}

StatusCode met_report(const Registry *registry, Buf *out) {
    int64_t total = (int64_t)registry->count;
    int64_t pending = 0;
    int64_t active = 0;
    int64_t done = 0;
    int64_t scheduled = 0;
    int64_t sched_minutes = 0;
    int64_t priority_sum = 0;
    int64_t duration_sum = 0;
    int64_t completion_bp = 0;
    int64_t mean_priority = 0;
    int64_t mean_duration = 0;
    int64_t median = 0;
    int64_t percentile = 0;
    int64_t utilization_bp = 0;
    int64_t *priorities = NULL;
    for (size_t index = 0; index < registry->count; index++) {
        const Task *task = &registry->items[index];
        pending += task->status == STATUS_PENDING ? 1 : 0;
        active += task->status == STATUS_ACTIVE ? 1 : 0;
        done += task->status == STATUS_DONE ? 1 : 0;
        scheduled += dom_scheduled(task) ? 1 : 0;
        sched_minutes += dom_scheduled(task) ? task->duration : 0;
        priority_sum += task->priority;
        duration_sum += task->duration;
    }
    if (registry->count > 0) {
        priorities = (int64_t *)malloc(registry->count * sizeof(int64_t));
        if (priorities == NULL) {
            return ST_INTERNAL;
        }
        for (size_t index = 0; index < registry->count; index++) {
            priorities[index] = registry->items[index].priority;
        }
    }
    completion_bp = total == 0 ? 0 : done * 10000 / total;
    utilization_bp = sched_minutes * 10000 / DAY_MINUTES;
    mean_priority = total == 0 ? 0 : priority_sum / total;
    mean_duration = total == 0 ? 0 : duration_sum / total;
    median = median_priority(priorities, registry->count);
    percentile = percentile90(priorities, registry->count);
    buf_appendf(out,
        "REPORT total=%" PRId64 " pending=%" PRId64 " active=%" PRId64 " done=%" PRId64
        " scheduled=%" PRId64 " sched_minutes=%" PRId64 " completion_bp=%" PRId64
        " median_priority=%" PRId64 " mean_priority=%" PRId64 " p90_priority=%" PRId64
        " mean_duration=%" PRId64 " utilization_bp=%" PRId64 "\n",
        total, pending, active, done, scheduled, sched_minutes, completion_bp,
        median, mean_priority, percentile, mean_duration, utilization_bp);
    free(priorities);
    return ST_OK;
}
