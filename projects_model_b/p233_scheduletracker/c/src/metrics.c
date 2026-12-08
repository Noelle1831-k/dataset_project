#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_median(const int64_t *values, int64_t count) {
    if (count == 0) {
        return 0;
    }
    int64_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int64_t count, int64_t numerator,
                       int64_t denominator) {
    if (count == 0) {
        return 0;
    }
    int64_t rank = (numerator * count + denominator - 1) / denominator;
    int64_t index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    return values[index];
}

int64_t met_conflicts(const Task *tasks, int64_t count) {
    int64_t pairs = 0;
    for (int64_t left = 0; left < count; ++left) {
        for (int64_t right = left + 1; right < count; ++right) {
            if (dom_overlaps(&tasks[left], &tasks[right])) {
                pairs += 1;
            }
        }
    }
    return pairs;
}

void met_compute(const Task *tasks, int64_t count, Metrics *metrics) {
    metrics->count = count;
    metrics->minutes = 0;
    metrics->conflicts = met_conflicts(tasks, count);
    int64_t *values = NULL;
    if (count > 0) {
        values = malloc((size_t)count * sizeof(int64_t));
        if (values != NULL) {
            for (int64_t index = 0; index < count; ++index) {
                values[index] = tasks[index].duration;
                metrics->minutes += tasks[index].duration;
            }
            qsort(values, (size_t)count, sizeof(int64_t), compare_values);
        }
    }
    metrics->mean = count == 0 ? 0 : metrics->minutes / count;
    metrics->median = values == NULL ? 0 : met_median(values, count);
    metrics->p90 = values == NULL ? 0 : met_percentile(values, count, 9, 10);
    metrics->utilization = count == 0 ? 0 :
        metrics->minutes * 10000 / DAY_MINUTES;
    if (metrics->utilization > 10000) {
        metrics->utilization = 10000;
    }
    metrics->top_id = 0;
    Task top;
    if (srch_best(tasks, count, &top)) {
        metrics->top_id = top.task_id;
    }
    free(values);
}

void met_render_report(const Registry *registry, char *out, size_t out_size) {
    int64_t count = 0;
    Task *tasks = reg_all_sorted(registry, &count);
    Metrics metrics;
    met_compute(tasks, count, &metrics);
    char top[32];
    if (metrics.top_id == 0) {
        snprintf(top, sizeof(top), "-");
    } else {
        snprintf(top, sizeof(top), "%" PRId64, metrics.top_id);
    }
    snprintf(out, out_size,
             "REPORT tasks=%" PRId64 " minutes=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " p90=%" PRId64 " conflicts=%" PRId64
             " utilization_bps=%" PRId64 " top=%s",
             metrics.count, metrics.minutes, metrics.mean, metrics.median,
             metrics.p90, metrics.conflicts, metrics.utilization, top);
    free(tasks);
}
