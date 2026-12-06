#include "app.h"

static int compare_ints(const void *left_ptr, const void *right_ptr) {
    int left = *(const int *)left_ptr;
    int right = *(const int *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

Stats analytics_compute(const Store *store) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    snprintf(stats.top, sizeof(stats.top), "%s", "none");
    if (store->count == 0) {
        return stats;
    }
    int total = 0;
    int rating_total = 0;
    int ratings[MAX_RECORDS];
    int cultures = 0;
    for (int pos = 0; pos < store->count; pos += 1) {
        const Record *record = &store->records[pos];
        total += record->duration;
        rating_total += record->rating;
        ratings[pos] = record->rating;
        bool repeated = false;
        for (int earlier = 0; earlier < pos; earlier += 1) {
            if (strcmp(store->records[earlier].culture, record->culture) == 0) {
                repeated = true;
                break;
            }
        }
        if (!repeated) {
            cultures += 1;
        }
    }
    qsort(ratings, (size_t)store->count, sizeof(int), compare_ints);
    const char *forms[4] = {"art", "dance", "music", "story"};
    int best_count = -1;
    for (int index = 0; index < 4; index += 1) {
        int form_count = 0;
        for (int pos = 0; pos < store->count; pos += 1) {
            if (strcmp(store->records[pos].form, forms[index]) == 0) {
                form_count += 1;
            }
        }
        if (form_count > best_count) {
            best_count = form_count;
            snprintf(stats.top, sizeof(stats.top), "%s", forms[index]);
        }
    }
    stats.count = store->count;
    stats.total = total;
    stats.avg = rating_total / store->count;
    stats.median = ratings[(store->count - 1) / 2];
    stats.cultures = cultures;
    return stats;
}

void analytics_line(const Store *store, char *output, size_t size) {
    Stats stats = analytics_compute(store);
    if (stats.count == 0) {
        snprintf(
            output,
            size,
            "STATS count=0 total_duration=0 avg_rating=0 median_rating=0 cultures=0 top_form=none");
        return;
    }
    snprintf(
        output,
        size,
        "STATS count=%d total_duration=%d avg_rating=%d median_rating=%d cultures=%d top_form=%s",
        stats.count,
        stats.total,
        stats.avg,
        stats.median,
        stats.cultures,
        stats.top);
}
