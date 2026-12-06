#include "app.h"

static int cmp_int(const void *pa, const void *pb) {
    int left = *(const int *)pa;
    int right = *(const int *)pb;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void compute_stats(Store *store, Stats *stats) {
    static int values[MAX_ENTRIES];
    int count = store->count;
    if (count == 0) {
        stats->count = 0;
        stats->total = 0;
        stats->avg = 0;
        stats->max_value = 0;
        stats->min_value = 0;
        stats->median = 0;
        stats->cats = 0;
        return;
    }
    int total = 0;
    int maximum = store->items[0].minutes;
    int minimum = store->items[0].minutes;
    for (int index = 0; index < count; index += 1) {
        int value = store->items[index].minutes;
        total += value;
        values[index] = value;
        if (value > maximum) {
            maximum = value;
        }
        if (value < minimum) {
            minimum = value;
        }
    }
    qsort(values, (size_t)count, sizeof(int), cmp_int);
    int median = values[(count - 1) / 2];
    stats->count = count;
    stats->total = total;
    stats->avg = total / count;
    stats->max_value = maximum;
    stats->min_value = minimum;
    stats->median = median;
    stats->cats = store_distinct_categories(store);
}

void format_stats(const Stats *stats, char *out, int out_size) {
    snprintf(out, (size_t)out_size,
             "STATS count=%d total=%d avg=%d max=%d min=%d median=%d cats=%d",
             stats->count, stats->total, stats->avg, stats->max_value, stats->min_value,
             stats->median, stats->cats);
}

int category_summary(Store *store, const char *category, CategorySummary *summary) {
    int count = 0;
    int total = 0;
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->items[index].category, category) != 0) {
            continue;
        }
        count += 1;
        total += store->items[index].minutes;
    }
    if (count == 0) {
        return 0;
    }
    int grand = store_total_minutes(store);
    int share = 0;
    if (grand > 0) {
        share = total * 10000 / grand;
    }
    copy_text(summary->category, category, MAX_TOKEN);
    summary->count = count;
    summary->total = total;
    summary->avg = total / count;
    summary->share = share;
    return 1;
}

void format_category(const CategorySummary *summary, char *out, int out_size) {
    snprintf(out, (size_t)out_size, "CAT %s count=%d total=%d avg=%d share=%d",
             summary->category, summary->count, summary->total, summary->avg,
             summary->share);
}
