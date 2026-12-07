#include "common.h"

static bool track_comes_before(const Track *left, const Track *right, int mode) {
    if (mode == 1 && left->score != right->score) {
        return left->score > right->score;
    }
    if (mode == 2 && left->level != right->level) {
        return left->level > right->level;
    }
    if (mode == 3 && left->key != right->key) {
        return left->key < right->key;
    }
    return strcmp(left->id, right->id) < 0;
}

StatusCode srch_filter(const Registry *registry, const FilterSpec *spec,
                       FilterRows *result) {
    result->rows = NULL;
    result->count = 0;
    if (spec->level_min > spec->level_max) {
        return ST_BAD_ARG;
    }
    if (registry->count == 0) {
        return ST_OK;
    }
    Track **rows = (Track **)malloc(registry->count * sizeof(Track *));
    if (rows == NULL) {
        return ST_BAD_ARG;
    }
    size_t count = 0;
    for (size_t i = 0; i < registry->count; ++i) {
        Track *track = &registry->items[i];
        if (spec->has_key && track->key != spec->key) {
            continue;
        }
        if (spec->has_style && track->style_index != spec->style_index) {
            continue;
        }
        if (track->level < spec->level_min || track->level > spec->level_max) {
            continue;
        }
        rows[count++] = track;
    }
    for (size_t i = 1; i < count; ++i) {
        Track *pivot = rows[i];
        size_t j = i;
        while (j > 0 && track_comes_before(pivot, rows[j - 1], spec->sort_mode)) {
            rows[j] = rows[j - 1];
            --j;
        }
        rows[j] = pivot;
    }
    if (spec->has_top && (int64_t)count > spec->top) {
        count = (size_t)spec->top;
    }
    result->rows = rows;
    result->count = count;
    return ST_OK;
}

void srch_free(FilterRows *rows) {
    free(rows->rows);
    rows->rows = NULL;
    rows->count = 0;
}
