#include "app.h"

static int rank_direction = 2;

static int compare_rank(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->trend.score != b->trend.score) {
        if (rank_direction == -1) {
            return a->trend.score < b->trend.score ? -1 : 1;
        }
        return a->trend.score > b->trend.score ? -1 : 1;
    }
    if (a->trend.vol != b->trend.vol) {
        return a->trend.vol < b->trend.vol ? -1 : 1;
    }
    if (a->series->id != b->series->id) {
        return a->series->id < b->series->id ? -1 : 1;
    }
    return 0;
}

size_t ranking_entries(const Store *store, int direction, size_t limit,
                       RankEntry *out, size_t max_entries) {
    size_t count = 0;
    size_t index = 0;
    while (index < store->len && count < max_entries) {
        Series *series = store->items[index];
        Trend trend = analytics_trend(series, 0);
        if (query_accepts(trend.score, direction)) {
            out[count].series = series;
            out[count].trend = trend;
            count += 1;
        }
        index += 1;
    }
    rank_direction = direction;
    qsort(out, count, sizeof(RankEntry), compare_rank);
    if (count > limit) {
        count = limit;
    }
    return count;
}
