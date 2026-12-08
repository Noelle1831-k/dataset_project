#include "common.h"

static int compare_i64(const void *lhs, const void *rhs) {
    int64_t left = *(const int64_t *)lhs;
    int64_t right = *(const int64_t *)rhs;
    return (left > right) - (left < right);
}

void met_scores(const Task *tasks, int n, ScoreStats *out) {
    out->mean = 0;
    out->median = 0;
    out->p90 = 0;
    out->low = 0;
    out->high = 0;
    if (n <= 0) {
        return;
    }
    int64_t values[MAX_TASKS];
    int64_t total = 0;
    for (int i = 0; i < n; i++) {
        values[i] = dom_score(&tasks[i]);
        total += values[i];
    }
    qsort(values, (size_t)n, sizeof(int64_t), compare_i64);
    out->mean = dom_trunc_div(total, (int64_t)n);
    int mid = n / 2;
    if (n % 2 == 1) {
        out->median = values[mid];
    } else {
        out->median = dom_trunc_div(values[mid - 1] + values[mid], 2);
    }
    int idx = (90 * (n - 1)) / 100;
    out->p90 = values[idx];
    out->low = values[0];
    out->high = values[n - 1];
}

void met_report(const Registry *reg, int64_t tick) {
    ScoreStats stats;
    met_scores(reg->items, reg->count, &stats);
    int64_t late = 0;
    for (int i = 0; i < reg->count; i++) {
        if (dom_is_late(&reg->items[i], tick)) {
            late++;
        }
    }
    printf("REPORT tick=%" PRId64 " total=%d todo=%d doing=%d done=%d blocked=%d\n",
           tick, reg->count, reg_status_count(reg, TODO), reg_status_count(reg, DOING),
           reg_status_count(reg, DONE), reg_status_count(reg, BLOCKED));
    printf("EFFORT todo=%" PRId64 " doing=%" PRId64 " done=%" PRId64 " blocked=%" PRId64 "\n",
           reg_status_effort(reg, TODO), reg_status_effort(reg, DOING),
           reg_status_effort(reg, DONE), reg_status_effort(reg, BLOCKED));
    printf("SCORE mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " max=%" PRId64 " min=%" PRId64 "\n",
           stats.mean, stats.median, stats.p90, stats.high, stats.low);
    printf("LATE n=%" PRId64 "\n", late);
}
