#include "app.h"

static int compare_int(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

Stats analytics_summarize(const Store *store, int metric) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    stats.metric = metric;
    int values[CAPACITY];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        values[count] = metric_value(&store->athletes[index], metric);
        count += 1;
        index += 1;
    }
    if (count == 0) {
        return stats;
    }
    int total = 0;
    int above = 0;
    index = 0;
    while (index < count) {
        total += values[index];
        if (values[index] > 75) {
            above += 1;
        }
        index += 1;
    }
    qsort(values, (size_t)count, sizeof(int), compare_int);
    stats.count = count;
    stats.sum = total;
    stats.min = values[0];
    stats.max = values[count - 1];
    stats.mean = total / count;
    stats.median = values[(count - 1) / 2];
    stats.above75 = above;
    return stats;
}

void analytics_format(const Stats *stats, char *out, size_t out_size) {
    snprintf(out, out_size,
             "STATS metric=%s count=%d sum=%d min=%d max=%d mean=%d "
             "median=%d above75=%d",
             metric_name(stats->metric), stats->count, stats->sum,
             stats->min, stats->max, stats->mean, stats->median,
             stats->above75);
}
