#include "app.h"

long long trunc_div(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    bool negative = (numerator < 0) != (denominator < 0);
    long long left = numerator < 0 ? -numerator : numerator;
    long long right = denominator < 0 ? -denominator : denominator;
    long long quotient = left / right;
    return negative ? -quotient : quotient;
}

static long long abs_diff(long long left, long long right) {
    long long difference = left - right;
    return difference < 0 ? -difference : difference;
}

long long median_of_sorted(const long long *values, int count) {
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return trunc_div(values[middle - 1] + values[middle], 2);
}

static int compare_long_long(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Statistics compute_stats(Store *store, const char *metric) {
    Item *items[MAX_ITEMS];
    int count = store_for_metric(store, metric, items, MAX_ITEMS);
    if (count == 0) {
        Statistics empty = {0, 0, 0, 0, 0, 0};
        return empty;
    }
    ranking_sort_asc(items, count);
    long long values[MAX_ITEMS];
    long long total = 0;
    int i;
    for (i = 0; i < count; i++) {
        values[i] = items[i]->value;
        total += items[i]->value;
    }
    Statistics stats;
    stats.count = count;
    stats.total = total;
    stats.minimum = values[0];
    stats.maximum = values[count - 1];
    stats.mean = trunc_div(total, count);
    stats.median = median_of_sorted(values, count);
    return stats;
}

void cmd_stats(Store *store, const char *metric) {
    Statistics stats = compute_stats(store, metric);
    printf("STATS %s %lld %lld %lld %lld %lld %lld\n", metric, stats.count,
           stats.total, stats.minimum, stats.maximum, stats.mean, stats.median);
}

void cmd_outliers(Store *store, const char *metric, long long factor) {
    Item *items[MAX_ITEMS];
    int count = store_for_metric(store, metric, items, MAX_ITEMS);
    ranking_sort_asc(items, count);
    long long values[MAX_ITEMS];
    int i;
    for (i = 0; i < count; i++) {
        values[i] = items[i]->value;
    }
    long long center = median_of_sorted(values, count);
    long long deviations[MAX_ITEMS];
    for (i = 0; i < count; i++) {
        deviations[i] = abs_diff(values[i], center);
    }
    if (count > 1) {
        qsort(deviations, (size_t)count, sizeof(long long), compare_long_long);
    }
    long long mad = median_of_sorted(deviations, count);
    long long threshold = factor * mad;
    Item *flagged[MAX_ITEMS];
    int flagged_count = 0;
    for (i = 0; i < count; i++) {
        if (abs_diff(items[i]->value, center) > threshold) {
            flagged[flagged_count] = items[i];
            flagged_count++;
        }
    }
    ranking_by_deviation(flagged, flagged_count, center);
    printf("OUTLIERS %s %lld %d\n", metric, factor, flagged_count);
    for (i = 0; i < flagged_count; i++) {
        long long deviation = abs_diff(flagged[i]->value, center);
        printf("OUT %s %lld %lld\n", flagged[i]->ident, flagged[i]->value, deviation);
    }
}

void cmd_report(Store *store) {
    char names[MAX_ITEMS][MAX_METRIC_LEN + 1];
    int count = store_metrics(store, names, MAX_ITEMS);
    printf("REPORT %d\n", count);
    int i;
    for (i = 0; i < count; i++) {
        Statistics stats = compute_stats(store, names[i]);
        printf("METRIC %s %lld %lld %lld %lld %lld\n", names[i], stats.count,
               stats.total, stats.minimum, stats.maximum, stats.mean);
    }
}
