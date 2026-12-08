#include "common.h"

static int compare_rank(const void *left, const void *right) {
    const Rival *a = (const Rival *)left;
    const Rival *b = (const Rival *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    if (a->best != b->best) {
        return a->best > b->best ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_rank(const Registry *registry, int64_t top, const char *car, bool has_car,
                     int64_t minimum, RankedRows *out) {
    Rival *selected;
    size_t i;
    size_t count = 0;
    out->rows = NULL;
    out->count = 0;
    out->eligible = 0;
    if (registry->count == 0) {
        return ST_OK;
    }
    selected = (Rival *)malloc(registry->count * sizeof(Rival));
    if (selected == NULL) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < registry->count; ++i) {
        const Rival *rival = &registry->items[i];
        if (rival->runs < 1 || rival->total < minimum) {
            continue;
        }
        if (has_car && strcmp(rival->car, car) != 0) {
            continue;
        }
        selected[count++] = *rival;
    }
    qsort(selected, count, sizeof(Rival), compare_rank);
    out->eligible = count;
    if ((size_t)top < count) {
        count = (size_t)top;
    }
    out->rows = selected;
    out->count = count;
    return ST_OK;
}

void srch_free(RankedRows *rows) {
    free(rows->rows);
    rows->rows = NULL;
    rows->count = 0;
    rows->eligible = 0;
}
