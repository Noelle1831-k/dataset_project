#include "common.h"

static int compare_i64(const void *left, const void *right) {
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

int64_t met_median(const int64_t *totals, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t *copy = (int64_t *)malloc((size_t)count * sizeof(int64_t));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, totals, (size_t)count * sizeof(int64_t));
    qsort(copy, (size_t)count, sizeof(int64_t), compare_i64);
    int64_t value = copy[(count - 1) / 2];
    free(copy);
    return value;
}

Stats met_compute(const Roll *rolls, int count) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    if (count <= 0) {
        return stats;
    }
    int64_t totals[MAX_ROLLS];
    int64_t sum = 0;
    int64_t maximum = 0;
    int64_t perfect = 0;
    for (int at = 0; at < count; at++) {
        totals[at] = rolls[at].total;
        sum += rolls[at].total;
        if (rolls[at].total > maximum) {
            maximum = rolls[at].total;
        }
        if (rolls[at].perfect) {
            perfect += 1;
        }
    }
    stats.count = count;
    stats.sum = sum;
    stats.mean_bp = sum * 10000 / count;
    stats.median = met_median(totals, count);
    stats.maximum = maximum;
    stats.perfect = perfect;
    return stats;
}

void met_stats_line(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap,
             "STATS rolls=%" PRId64 " sum=%" PRId64 " mean_bp=%" PRId64
             " median=%" PRId64 " max=%" PRId64 " perfect=%" PRId64,
             stats->count, stats->sum, stats->mean_bp,
             stats->median, stats->maximum, stats->perfect);
}
