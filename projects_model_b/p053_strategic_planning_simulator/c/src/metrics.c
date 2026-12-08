#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

int64_t met_median(int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), compare_values);
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int64_t met_percentile(int64_t *values, size_t count, int64_t percent) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), compare_values);
    int64_t rank = (percent * (int64_t)count + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    return values[(size_t)(rank - 1)];
}

void met_rollup(Plan *const *plans, size_t count, int64_t *mean,
                int64_t *median, int64_t *p90) {
    *mean = 0;
    *median = 0;
    *p90 = 0;
    if (count == 0) {
        return;
    }
    int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) {
        return;
    }
    int64_t total = 0;
    size_t index;
    for (index = 0; index < count; index++) {
        values[index] = dom_score_plan(plans[index]);
        total += values[index];
    }
    *mean = total / (int64_t)count;
    *median = met_median(values, count);
    *p90 = met_percentile(values, count, 90);
    free(values);
}

int met_render_score(const Plan *plan, char *out, size_t cap) {
    int64_t score = dom_score_plan(plan);
    return snprintf(out, cap, "SCORE id=%s score=%" PRId64 " grade=%c"
                    " status=%s ratio_bp=%" PRId64,
                    plan->pid, score, dom_grade_for(score),
                    dom_plan_status(plan), dom_ratio_bp(plan));
}

int met_render_state(const Plan *plan, char *out, size_t cap) {
    return snprintf(out, cap, "PLAN id=%s sector=%s priority=%" PRId64
                    " cost=%" PRId64 " progress=%" PRId64 " spent=%" PRId64
                    " status=%s",
                    plan->pid, plan->sector, plan->priority, plan->cost,
                    plan->progress, plan->spent, dom_plan_status(plan));
}
