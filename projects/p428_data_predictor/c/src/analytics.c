#include "app.h"

static int compare_targets(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long floor_div(long long total, long long count) {
    long long quotient = total / count;
    if (total % count != 0 && total < 0) {
        quotient -= 1;
    }
    return quotient;
}

void stats_snapshot(Store *store, Stats *stats) {
    stats->count = store->len;
    stats->mean_x1 = 0;
    stats->mean_x2 = 0;
    stats->mean_y = 0;
    stats->median_y = 0;
    stats->min_y = 0;
    stats->max_y = 0;
    if (store->len == 0) {
        return;
    }
    long long sum_x1 = 0;
    long long sum_x2 = 0;
    long long sum_y = 0;
    int *targets = (int *)malloc(sizeof(int) * (size_t)store->len);
    if (targets == NULL) {
        return;
    }
    for (int pos = 0; pos < store->len; ++pos) {
        sum_x1 += store->rows[pos].x1;
        sum_x2 += store->rows[pos].x2;
        sum_y += store->rows[pos].y;
        targets[pos] = (int)store->rows[pos].y;
    }
    qsort(targets, (size_t)store->len, sizeof(int), compare_targets);
    stats->mean_x1 = floor_div(sum_x1, stats->count);
    stats->mean_x2 = floor_div(sum_x2, stats->count);
    stats->mean_y = floor_div(sum_y, stats->count);
    stats->median_y = targets[(stats->count - 1) / 2];
    stats->min_y = targets[0];
    stats->max_y = targets[stats->count - 1];
    free(targets);
}

void stats_command(Store *store) {
    Stats stats;
    stats_snapshot(store, &stats);
    if (stats.count == 0) {
        printf("OK count=0\n");
        return;
    }
    printf("OK count=%d mean_x1=%lld mean_x2=%lld mean_y=%lld "
           "median_y=%d min_y=%d max_y=%d\n",
           stats.count, stats.mean_x1, stats.mean_x2, stats.mean_y,
           stats.median_y, stats.min_y, stats.max_y);
}
