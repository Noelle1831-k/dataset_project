#include "app.h"

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

Trend analytics_trend(const Series *series, size_t window) {
    Trend trend;
    size_t width = window == 0 ? series->len : window;
    size_t start = series->len - width;
    trend.window = width;
    trend.first = series->values[start];
    trend.last = series->values[series->len - 1];
    trend.delta = trend.last - trend.first;
    long long gross = 0;
    size_t index = start + 1;
    while (index < series->len) {
        long long diff = (long long)series->values[index] -
                         series->values[index - 1];
        gross += diff >= 0 ? diff : -diff;
        index += 1;
    }
    trend.gross = gross;
    if (gross == 0) {
        trend.score = 0;
    } else if (trend.delta >= 0) {
        trend.score = ((long long)trend.delta * 10000) / gross;
    } else {
        trend.score = -(((long long)(-trend.delta) * 10000) / gross);
    }
    trend.vol = gross / (long long)(width - 1);
    trend.dir = query_classify(trend.score);
    return trend;
}

Stats analytics_stats(const Store *store) {
    Stats stat;
    memset(&stat, 0, sizeof(stat));
    stat.series = (int)store->len;
    if (store->len == 0) {
        return stat;
    }
    stat.points = (long long)store_total_points(store);
    stat.mean_len = stat.points / stat.series;
    int *latest = (int *)malloc(sizeof(int) * store->len);
    if (latest == NULL) {
        return stat;
    }
    const Series *best = store->items[0];
    Trend best_trend = analytics_trend(best, 0);
    size_t index = 0;
    while (index < store->len) {
        const Series *series = store->items[index];
        Trend trend = analytics_trend(series, 0);
        if (trend.dir == 1) {
            stat.up += 1;
        } else if (trend.dir == -1) {
            stat.down += 1;
        } else {
            stat.flat += 1;
        }
        latest[index] = series->values[series->len - 1];
        if (trend.score > best_trend.score ||
            (trend.score == best_trend.score && trend.vol < best_trend.vol) ||
            (trend.score == best_trend.score && trend.vol == best_trend.vol &&
             series->id < best->id)) {
            best = series;
            best_trend = trend;
        }
        index += 1;
    }
    qsort(latest, store->len, sizeof(int), compare_ints);
    int middle = stat.series / 2;
    if (stat.series % 2 == 1) {
        stat.median = latest[middle];
    } else {
        long long total = (long long)latest[middle - 1] + latest[middle];
        stat.median = (int)(total >= 0 ? total / 2 : -((-total) / 2));
    }
    stat.best = best->id;
    stat.best_score = best_trend.score;
    free(latest);
    return stat;
}
