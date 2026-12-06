#include "app.h"

int mean_relevance(const Store *st) {
    long long total = 0;
    int i = 0;
    if (st->count == 0) {
        return 0;
    }
    for (i = 0; i < st->count; i += 1) {
        total += relevance(st, &st->arts[i]);
    }
    return (int)(total / (long long)st->count);
}

int max_relevance(const Store *st) {
    int best = 0;
    int i = 0;
    for (i = 0; i < st->count; i += 1) {
        int val = relevance(st, &st->arts[i]);
        if (i == 0 || val > best) {
            best = val;
        }
    }
    return best;
}

int min_relevance(const Store *st) {
    int best = 0;
    int i = 0;
    for (i = 0; i < st->count; i += 1) {
        int val = relevance(st, &st->arts[i]);
        if (i == 0 || val < best) {
            best = val;
        }
    }
    return best;
}

int word_total(const Store *st) {
    int total = 0;
    int i = 0;
    for (i = 0; i < st->count; i += 1) {
        total += st->arts[i].words;
    }
    return total;
}

int stats_block(const Store *st, int *values) {
    values[0] = st->count;
    values[1] = st->bookmark_count;
    values[2] = store_distinct_topics(st);
    values[3] = store_distinct_sources(st);
    values[4] = mean_relevance(st);
    values[5] = max_relevance(st);
    return 6;
}

int format_stats(const Store *st, char out[][OUT_LINE_MAX], int cap) {
    const char *keys[6] = {"total", "bookmarked", "topics", "sources", "mean_rel", "max_rel"};
    int values[6] = {0, 0, 0, 0, 0, 0};
    int count = stats_block(st, values);
    int i = 0;
    if (cap < count) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        snprintf(out[i], OUT_LINE_MAX, "%s=%d", keys[i], values[i]);
    }
    return count;
}
