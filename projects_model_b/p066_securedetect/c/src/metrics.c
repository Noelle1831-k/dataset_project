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

static int64_t nearest_rank(const int64_t *ordered, int count, int percentile) {
    if (count == 0) {
        return 0;
    }
    int64_t rank = ((int64_t)percentile * count + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    return ordered[rank - 1];
}

ScoreStats met_summarize(const int64_t *values, int count) {
    ScoreStats stats;
    memset(&stats, 0, sizeof(stats));
    if (count <= 0) {
        return stats;
    }
    int64_t *ordered = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (ordered == NULL) {
        return stats;
    }
    memcpy(ordered, values, (size_t)count * sizeof(int64_t));
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t total = 0;
    for (int index = 0; index < count; index += 1) {
        total += ordered[index];
    }
    stats.mean = total / count;
    stats.median = ordered[(count - 1) / 2];
    stats.p95 = nearest_rank(ordered, count, 95);
    stats.maximum = ordered[count - 1];
    stats.minimum = ordered[0];
    free(ordered);
    return stats;
}

void met_render_report(const Registry *registry, char *buffer, size_t size) {
    Aggregates totals = reg_count(registry);
    int count = registry->count;
    int64_t *scores = NULL;
    if (count > 0) {
        scores = (int64_t *)malloc((size_t)count * sizeof(int64_t));
        if (scores != NULL) {
            for (int index = 0; index < count; index += 1) {
                scores[index] = dom_score(&registry->items[index]);
            }
        }
    }
    ScoreStats stats = scores == NULL ? (ScoreStats){0, 0, 0, 0, 0}
                                      : met_summarize(scores, count);
    snprintf(buffer, size,
             "REPORT total=%" PRId64 " open=%" PRId64 " mitigated=%" PRId64
             " ignored=%" PRId64 " alerts=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p95=%" PRId64 " max=%" PRId64 " min=%" PRId64,
             totals.total, totals.open, totals.mitigated, totals.ignored, totals.alerts,
             stats.mean, stats.median, stats.p95, stats.maximum, stats.minimum);
    free(scores);
}
