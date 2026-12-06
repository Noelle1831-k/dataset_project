#include "app.h"

static int number_compare(const void *left_ptr, const void *right_ptr) {
    long long left = *(const long long *)left_ptr;
    long long right = *(const long long *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

long long lower_median(long long *values, int count) {
    int middle;
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(long long), number_compare);
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int collect_subset(const Store *store, const char *region, const char *kind,
                   Entry *out, int capacity) {
    int count = store_snapshot(store, out, capacity);
    int kept = 0;
    int i = 0;
    while (i < count) {
        if (matches_entry(&out[i], region, kind, 0)) {
            out[kept] = out[i];
            kept += 1;
        }
        i += 1;
    }
    return kept;
}

Stats compute_stats(const Store *store, const char *region, const char *kind) {
    Entry chosen[MAX_ENTRIES];
    long long qualities[MAX_ENTRIES];
    long long visits[MAX_ENTRIES];
    Stats stats;
    int count = collect_subset(store, region, kind, chosen, MAX_ENTRIES);
    int i = 0;
    stats.count = count;
    stats.total_quality = 0;
    stats.avg_quality = 0;
    stats.median_quality = 0;
    stats.max_quality = 0;
    stats.total_visits = 0;
    stats.avg_visits = 0;
    stats.median_visits = 0;
    stats.regions = 0;
    if (count == 0) {
        return stats;
    }
    while (i < count) {
        qualities[i] = chosen[i].quality;
        visits[i] = chosen[i].visits;
        stats.total_quality += chosen[i].quality;
        stats.total_visits += chosen[i].visits;
        if (chosen[i].quality > stats.max_quality) {
            stats.max_quality = chosen[i].quality;
        }
        i += 1;
    }
    stats.avg_quality = stats.total_quality / stats.count;
    stats.median_quality = lower_median(qualities, count);
    stats.avg_visits = stats.total_visits / stats.count;
    stats.median_visits = lower_median(visits, count);
    stats.regions = distinct_regions(chosen, count);
    return stats;
}

void stats_line(const Stats *stats, char *out, size_t capacity) {
    snprintf(out, capacity, "STATS %lld %lld %lld %lld %lld %lld %lld %lld %lld",
             stats->count, stats->total_quality, stats->avg_quality,
             stats->median_quality, stats->max_quality, stats->total_visits,
             stats->avg_visits, stats->median_visits, stats->regions);
}
