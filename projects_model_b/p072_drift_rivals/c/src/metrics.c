#include "common.h"

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t mean_values(const int64_t *values, size_t count) {
    int64_t total = 0;
    size_t i;
    if (count == 0) {
        return 0;
    }
    for (i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / (int64_t)count;
}

static int64_t median_values(const int64_t *sorted, size_t count) {
    size_t middle;
    if (count == 0) {
        return 0;
    }
    middle = count / 2;
    if (count % 2 == 1) {
        return sorted[middle];
    }
    return (sorted[middle - 1] + sorted[middle]) / 2;
}

static int64_t percentile_values(const int64_t *sorted, size_t count, int percent) {
    size_t index;
    if (count == 0) {
        return 0;
    }
    index = (count - 1) * (size_t)percent / 100;
    return sorted[index];
}

void met_evaluate(const Registry *registry, MetricsSummary *summary) {
    int64_t *totals;
    size_t i;
    size_t count = 0;
    memset(summary, 0, sizeof(*summary));
    summary->rivals = (int64_t)registry->count;
    summary->runs = reg_run_total(registry);
    if (registry->count == 0) {
        return;
    }
    totals = (int64_t *)malloc(registry->count * sizeof(int64_t));
    if (totals == NULL) {
        return;
    }
    for (i = 0; i < registry->count; ++i) {
        const Rival *rival = &registry->items[i];
        if (rival->runs > 0) {
            totals[count++] = rival->total;
            summary->total += rival->total;
            if (rival->total > summary->best) {
                summary->best = rival->total;
            }
        }
    }
    qsort(totals, count, sizeof(int64_t), compare_i64);
    summary->scored = (int64_t)count;
    summary->mean = mean_values(totals, count);
    summary->median = median_values(totals, count);
    summary->p90 = percentile_values(totals, count, 90);
    for (i = 0; i < count; ++i) {
        if (totals[i] > 2 * summary->mean) {
            summary->outliers += 1;
        }
    }
    free(totals);
}

void met_stats_line(const MetricsSummary *summary, char *out, size_t cap) {
    snprintf(out, cap, "STATS rivals=%" PRId64 " scored=%" PRId64 " runs=%" PRId64
             " total=%" PRId64 " best=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " outliers=%" PRId64,
             summary->rivals, summary->scored, summary->runs, summary->total,
             summary->best, summary->mean, summary->median, summary->p90,
             summary->outliers);
}

void met_board_header(size_t count, size_t eligible, char *out, size_t cap) {
    snprintf(out, cap, "BOARD count=%zu eligible=%zu", count, eligible);
}

void met_rank_line(size_t rank, const Rival *rival, char *out, size_t cap) {
    snprintf(out, cap, "RANK rank=%zu id=%s total=%" PRId64 " best=%" PRId64
             " runs=%" PRId64, rank, rival->id, rival->total, rival->best, rival->runs);
}
