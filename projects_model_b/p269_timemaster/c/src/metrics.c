#include "common.h"

static int compare_i64(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int64_t median_of(int64_t *values, int count) {
    int middle;
    if (count <= 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t percentile_of(int64_t *values, int count, int percent) {
    int index;
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    index = (count - 1) * percent / 100;
    return values[index];
}

void met_report(const Registry *registry) {
    Totals totals;
    int64_t scores[MAX_TASKS];
    int64_t priorities[MAX_TASKS];
    int count = registry->count;
    int index;
    int64_t remaining;
    int64_t utilization;
    int64_t average = 0;
    int64_t median_score = 0;
    int64_t p90 = 0;
    int64_t maximum = 0;
    int64_t median_priority;
    int64_t sum = 0;
    reg_totals(registry, &totals);
    remaining = registry->budget - totals.used;
    utilization = totals.used * 10000 / registry->budget;
    for (index = 0; index < count; ++index) {
        scores[index] = dom_score(&registry->tasks[index]);
        priorities[index] = registry->tasks[index].priority;
        sum += scores[index];
    }
    if (count > 0) {
        average = sum / count;
        median_score = median_of(scores, count);
        p90 = percentile_of(scores, count, 90);
        maximum = scores[count - 1];
        for (index = 1; index < count; ++index) {
            if (scores[index] > maximum) {
                maximum = scores[index];
            }
        }
    }
    median_priority = median_of(priorities, count);
    printf("OK REPORT tasks=%d pending=%" PRId64 " active=%" PRId64
           " done=%" PRId64 "\n", count, totals.pending, totals.active,
           totals.done);
    printf("STAT planned=%" PRId64 " used=%" PRId64 " remaining=%" PRId64
           " utilization_bp=%" PRId64 "\n", totals.planned, totals.used,
           remaining, utilization);
    printf("SCORE avg=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " max=%" PRId64 " priority_median=%" PRId64 "\n",
           average, median_score, p90, maximum, median_priority);
}
