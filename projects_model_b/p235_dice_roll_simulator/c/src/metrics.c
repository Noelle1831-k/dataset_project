#include "common.h"

static int compare_i64(const void *left, const void *right) {
    const int64_t first = *(const int64_t *)left;
    const int64_t second = *(const int64_t *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

int64_t met_isqrt(int64_t value) {
    int64_t low = 0;
    int64_t high = value + 1;
    if (value < 0) {
        return 0;
    }
    while (low + 1 < high) {
        int64_t mid = low + (high - low) / 2;
        if (mid * mid <= value) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return low;
}

int64_t met_percentile(const int64_t *values, int n, int64_t pct) {
    int64_t index = 0;
    if (n <= 0) {
        return 0;
    }
    index = ((int64_t)n - 1) * pct / 100;
    return values[index];
}

void met_print_stats(const int64_t *sums, int n) {
    int64_t values[MAX_ROLLS];
    int64_t total = 0;
    int64_t squares = 0;
    int64_t mean = 0;
    int64_t median = 0;
    int64_t numerator = 0;
    int64_t variance = 0;
    int64_t sd = 0;
    int64_t p25 = 0;
    int64_t p75 = 0;
    for (int i = 0; i < n; i++) {
        values[i] = sums[i];
    }
    qsort(values, (size_t)n, sizeof(int64_t), compare_i64);
    for (int i = 0; i < n; i++) {
        total += values[i];
        squares += values[i] * values[i];
    }
    mean = total / n;
    if (n % 2 == 1) {
        median = values[n / 2];
    } else {
        median = (values[n / 2 - 1] + values[n / 2]) / 2;
    }
    numerator = squares * n - total * total;
    variance = numerator / ((int64_t)n * n);
    sd = met_isqrt(variance);
    p25 = met_percentile(values, n, 25);
    p75 = met_percentile(values, n, 75);
    printf("STATS N=%d MEAN=%" PRId64 " MEDIAN=%" PRId64 " MIN=%" PRId64 " MAX=%" PRId64
           " P25=%" PRId64 " P75=%" PRId64 " SD=%" PRId64 "\n",
           n, mean, median, values[0], values[n - 1], p25, p75, sd);
}
