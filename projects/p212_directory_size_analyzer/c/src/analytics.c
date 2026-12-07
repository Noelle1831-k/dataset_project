#include "app.h"

static int compare_size(const void *left, const void *right) {
    long long first = *(const long long *)left;
    long long second = *(const long long *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

long long middle_value(long long *sizes, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return sizes[count / 2];
    }
    long long left = sizes[count / 2 - 1];
    long long right = sizes[count / 2];
    long long total = left + right;
    return total / 2;
}

void compute_stats(const Store *store, Stats *values) {
    Dir rows[MAX_DIRS];
    int total = store_snapshot(store, rows);
    values->count = (long long)total;
    values->total = 0;
    values->mean = 0;
    values->median = 0;
    values->maximum = 0;
    values->minimum = 0;
    values->outliers = 0;
    values->maxdepth = 0;
    if (total == 0) {
        return;
    }
    long long sizes[MAX_DIRS];
    long long sum = 0;
    long long maximum = 0;
    long long minimum = rows[0].size;
    long long maxdepth = 0;
    int index = 0;
    while (index < total) {
        const Dir *record = &rows[index];
        sum += record->size;
        sizes[index] = record->size;
        if (record->size > maximum) {
            maximum = record->size;
        }
        if (record->size < minimum) {
            minimum = record->size;
        }
        if ((long long)record->depth > maxdepth) {
            maxdepth = (long long)record->depth;
        }
        index += 1;
    }
    qsort(sizes, (size_t)total, sizeof(long long), compare_size);
    long long mean = sum / (long long)total;
    long long threshold = mean * 2;
    long long outliers = 0;
    index = 0;
    while (index < total) {
        if (sizes[index] > threshold) {
            outliers += 1;
        }
        index += 1;
    }
    values->total = sum;
    values->mean = mean;
    values->median = middle_value(sizes, total);
    values->maximum = maximum;
    values->minimum = minimum;
    values->outliers = outliers;
    values->maxdepth = maxdepth;
}

void format_stats(const Stats *values, char *out, int cap) {
    snprintf(out, (size_t)cap, "OK STATS %lld %lld %lld %lld %lld %lld %lld %lld", values->count, values->total,
             values->mean, values->median, values->maximum, values->minimum, values->outliers, values->maxdepth);
}
