#include "app.h"

static int compare_longs(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a != b) {
        return a < b ? -1 : 1;
    }
    return 0;
}

Stats describe_metric(const Store *store, const char *metric) {
    Stats stats;
    Point items[MAX_POINTS];
    int count = store_collect(store, metric, items, MAX_POINTS);
    stats.n = count;
    stats.sum = 0;
    stats.min_value = 0;
    stats.max_value = 0;
    stats.mean = 0;
    stats.median = 0;
    stats.mad = 0;
    stats.span = 0;
    stats.scale = 1;
    if (count == 0) {
        return stats;
    }
    long long total = 0;
    long long low = items[0].value;
    long long high = low;
    for (int i = 0; i < count; i += 1) {
        long long value = items[i].value;
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    long long mean = trunc_div(total, count);
    long long values[MAX_POINTS];
    for (int i = 0; i < count; i += 1) {
        values[i] = items[i].value;
    }
    qsort(values, (size_t)count, sizeof(long long), compare_longs);
    long long median = values[(count - 1) / 2];
    long long devs[MAX_POINTS];
    for (int i = 0; i < count; i += 1) {
        devs[i] = deviation(values[i], mean);
    }
    qsort(devs, (size_t)count, sizeof(long long), compare_longs);
    long long mad = devs[(count - 1) / 2];
    long long scale = mad > 1 ? mad : 1;
    stats.sum = total;
    stats.min_value = low;
    stats.max_value = high;
    stats.mean = mean;
    stats.median = median;
    stats.mad = mad;
    stats.span = high - low;
    stats.scale = scale;
    return stats;
}

void format_stats(const Stats *stats, char *out, size_t size) {
    snprintf(out, size, "STATS %lld %lld %lld %lld %lld %lld %lld %lld",
             stats->n, stats->sum, stats->min_value, stats->max_value,
             stats->mean, stats->median, stats->mad, stats->span);
}

long long deviation(long long value, long long mean) {
    long long delta = value - mean;
    return delta < 0 ? -delta : delta;
}

long long score_bp(long long dev, long long scale) {
    long long divisor = scale > 0 ? scale : 1;
    return trunc_div(dev * 10000, divisor);
}
