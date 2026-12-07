#include "app.h"

static int rank_compare(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    if (a->high != b->high) {
        return a->high > b->high ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int ranking_rows(const Store *store, RankRow *rows, int limit) {
    int count = 0;
    for (int i = 0; i < store->count && count < limit; ++i) {
        const Layer *layer = &store->items[i];
        Totals summary = totals(layer);
        RankRow *row = &rows[count];
        row->total = summary.total;
        row->high = summary.high;
        row->low = summary.low;
        row->distinct = distinct_count(layer);
        strncpy(row->id, layer->id, ID_MAX);
        row->id[ID_MAX] = '\0';
        count += 1;
    }
    return count;
}

void rank_line(const Store *store, int limit, char *out) {
    RankRow *rows = (RankRow *)malloc((size_t)store->count * sizeof(RankRow) + sizeof(RankRow));
    char field[48];
    if (rows == NULL) {
        set_err(out, "NOENT");
        return;
    }
    int count = ranking_rows(store, rows, store->count);
    qsort(rows, (size_t)count, sizeof(RankRow), rank_compare);
    int take = limit;
    if (take > count) {
        take = count;
    }
    set_ok(out, "RANK");
    snprintf(field, sizeof(field), "%d", take);
    append_field(out, field);
    for (int i = 0; i < take; ++i) {
        append_field(out, rows[i].id);
        snprintf(field, sizeof(field), "%lld", rows[i].total);
        append_field(out, field);
        snprintf(field, sizeof(field), "%d", rows[i].high);
        append_field(out, field);
        snprintf(field, sizeof(field), "%d", rows[i].distinct);
        append_field(out, field);
    }
    free(rows);
}
