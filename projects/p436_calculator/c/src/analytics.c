#include "app.h"

long long median_of(long long *values, int n) {
    if (n == 0) {
        return 0;
    }
    int i = 1;
    while (i < n) {
        long long key = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > key) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
        i += 1;
    }
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return trunc_div(values[mid - 1] + values[mid], 2);
}

void summary(Store *store, Stats *stats) {
    stats->count = (long long)store->count;
    if (store->count == 0) {
        stats->sum = 0;
        stats->min_value = 0;
        stats->max_value = 0;
        stats->mean = 0;
        stats->median = 0;
        return;
    }
    long long total = 0;
    long long low = store->vars[0].value;
    long long high = store->vars[0].value;
    long long values[MAX_VARS];
    int i = 0;
    while (i < store->count) {
        long long value = store->vars[i].value;
        total += value;
        values[i] = value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
        i += 1;
    }
    stats->sum = total;
    stats->min_value = low;
    stats->max_value = high;
    stats->mean = trunc_div(total, stats->count);
    stats->median = median_of(values, store->count);
}

void format_stats(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap, "OK STATS %lld %lld %lld %lld %lld %lld",
             stats->count, stats->sum, stats->min_value, stats->max_value,
             stats->mean, stats->median);
}
