#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->dev != b->dev) {
        return a->dev > b->dev ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_top(const Store *store, const char *metric, long long k, RankRow *out, int max_out) {
    Point items[MAX_POINTS];
    int count = store_collect(store, metric, items, MAX_POINTS);
    Stats stats = describe_metric(store, metric);
    RankRow rows[MAX_POINTS];
    for (int i = 0; i < count; i += 1) {
        rows[i].dev = deviation(items[i].value, stats.mean);
        rows[i].score = score_bp(rows[i].dev, stats.scale);
        strncpy(rows[i].id, items[i].id, MAX_ID_LEN);
        rows[i].id[MAX_ID_LEN] = '\0';
        rows[i].value = items[i].value;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rows);
    int limit = (int)k;
    if (limit > count) {
        limit = count;
    }
    if (limit > max_out) {
        limit = max_out;
    }
    for (int i = 0; i < limit; i += 1) {
        out[i] = rows[i];
    }
    return limit;
}

int scan_anomalies(const Store *store, const char *metric, long long bp, long long k,
                   long long *total, RankRow *out, int max_out) {
    Point items[MAX_POINTS];
    int count = store_collect(store, metric, items, MAX_POINTS);
    Stats stats = describe_metric(store, metric);
    RankRow flagged[MAX_POINTS];
    int found = 0;
    for (int i = 0; i < count; i += 1) {
        long long dev = deviation(items[i].value, stats.mean);
        long long score = score_bp(dev, stats.scale);
        if (score >= bp) {
            flagged[found].dev = dev;
            flagged[found].score = score;
            strncpy(flagged[found].id, items[i].id, MAX_ID_LEN);
            flagged[found].id[MAX_ID_LEN] = '\0';
            flagged[found].value = items[i].value;
            found += 1;
        }
    }
    qsort(flagged, (size_t)found, sizeof(RankRow), compare_rows);
    *total = found;
    int limit = (int)k;
    if (limit > found) {
        limit = found;
    }
    if (limit > max_out) {
        limit = max_out;
    }
    for (int i = 0; i < limit; i += 1) {
        out[i] = flagged[i];
    }
    return limit;
}
