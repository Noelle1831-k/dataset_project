#include "app.h"

static int rank_cmp(const void *left, const void *right)
{
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->slope < b->slope) {
        return 1;
    }
    if (a->slope > b->slope) {
        return -1;
    }
    return strcmp(a->id, b->id);
}

int rank_series(const Store *st, int limit, RankRow *out)
{
    Series *order[MAX_SERIES];
    store_ids_sorted(st, order);
    int rows = 0;
    for (int i = 0; i < st->count; i += 1) {
        Trend trend;
        if (!compute_trend(order[i], &trend)) {
            continue;
        }
        strncpy(out[rows].id, order[i]->id, ID_CAP - 1);
        out[rows].id[ID_CAP - 1] = '\0';
        out[rows].slope = trend.slope;
        rows += 1;
    }
    qsort(out, (size_t)rows, sizeof(RankRow), rank_cmp);
    if (limit > rows) {
        limit = rows;
    }
    return limit;
}
