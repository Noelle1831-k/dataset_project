#include "app.h"

static int compare_longs(const void *left_raw, const void *right_raw) {
    long long left = *(const long long *)left_raw;
    long long right = *(const long long *)right_raw;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

long long lower_median(long long *values, int count) {
    if (count < 1) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), compare_longs);
    int index = (count - 1) / 2;
    return values[index];
}

void stat_report(Store *store, Buffer *out) {
    if (store->len == 0) {
        buf_line(out, "STAT 0 0 0 0 0 0 0 0 0");
        return;
    }
    long long total = 0;
    int max_score = 0;
    int critical = 0;
    int high = 0;
    int medium = 0;
    int low = 0;
    long long *sizes = malloc((size_t)store->len * sizeof(long long));
    if (sizes == NULL) {
        buf_line(out, "ERR ARGS");
        return;
    }
    int index = 0;
    while (index < store->len) {
        Flow *flow = &store->items[index];
        total += flow->bytes;
        sizes[index] = flow->bytes;
        int score = risk_score(flow);
        if (score > max_score) {
            max_score = score;
        }
        char band[16];
        risk_band(score, band, sizeof(band));
        if (strcmp(band, "CRITICAL") == 0) {
            critical += 1;
        } else if (strcmp(band, "HIGH") == 0) {
            high += 1;
        } else if (strcmp(band, "MEDIUM") == 0) {
            medium += 1;
        } else {
            low += 1;
        }
        index += 1;
    }
    long long count = (long long)store->len;
    long long mean = total / count;
    long long median = lower_median(sizes, store->len);
    buf_line(out, "STAT %lld %lld %lld %lld %d %d %d %d %d", count, total, mean, median, max_score, critical, high,
             medium, low);
    free(sizes);
}
