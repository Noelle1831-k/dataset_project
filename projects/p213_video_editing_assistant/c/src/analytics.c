#include "app.h"

static int median_scores(const int *values, int size) {
    if (size == 0) {
        return 0;
    }
    int middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int score_compare(const void *left_pointer, const void *right_pointer) {
    int left = *(const int *)left_pointer;
    int right = *(const int *)right_pointer;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

void build_stats(const Store *store, Stats *stats) {
    int size = (int)store->count;
    int *scores = NULL;
    if (size > 0) {
        scores = (int *)malloc((size_t)size * sizeof(int));
    }
    int edited = 0;
    size_t i = 0;
    while (i < store->count) {
        if (scores != NULL) {
            scores[i] = score_of(store->items[i]);
        }
        if (store->items[i]->edits > 0) {
            edited += 1;
        }
        i += 1;
    }
    if (scores != NULL && size > 1) {
        qsort(scores, (size_t)size, sizeof(int), score_compare);
    }
    int total = 0;
    i = 0;
    while ((int)i < size) {
        total += scores[i];
        i += 1;
    }
    stats->count = size;
    stats->edited = edited;
    stats->sum = total;
    stats->avg = size == 0 ? 0 : total / size;
    stats->median = scores == NULL ? 0 : median_scores(scores, size);
    stats->min_score = size == 0 ? 0 : scores[0];
    stats->max_score = size == 0 ? 0 : scores[size - 1];
    Item leader;
    int found = ranked_clips(store, 1, &leader, 1);
    if (found > 0) {
        snprintf(stats->top, sizeof(stats->top), "%s", leader.id);
    } else {
        snprintf(stats->top, sizeof(stats->top), "-");
    }
    free(scores);
}

void format_stats(const Stats *stats, char *out, size_t out_cap) {
    snprintf(out, out_cap,
             "STATS count=%d edited=%d sum=%d avg=%d median=%d min=%d max=%d top=%s",
             stats->count, stats->edited, stats->sum, stats->avg, stats->median,
             stats->min_score, stats->max_score, stats->top);
}
