#include "common.h"

bool srch_matches(const Runner *runner, const Args *args) {
    if (args->has_class && strcmp(runner->archetype, args->archetype) != 0) {
        return false;
    }
    if (args->has_status && strcmp(runner->status, args->status) != 0) {
        return false;
    }
    if (args->has_min_dist && runner->distance < args->min_dist) {
        return false;
    }
    if (args->has_min_score && runner->score < args->min_score) {
        return false;
    }
    return true;
}

static int cmp_filter(const void *left, const void *right) {
    const Runner *a = *(const Runner *const *)left;
    const Runner *b = *(const Runner *const *)right;
    if (a->distance != b->distance) {
        return a->distance > b->distance ? -1 : 1;
    }
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->rid, b->rid);
}

static int cmp_board(const void *left, const void *right) {
    const Runner *a = *(const Runner *const *)left;
    const Runner *b = *(const Runner *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->distance != b->distance) {
        return a->distance > b->distance ? -1 : 1;
    }
    if (a->kills != b->kills) {
        return a->kills > b->kills ? -1 : 1;
    }
    return strcmp(a->rid, b->rid);
}

void srch_filter(const Registry *reg, const Args *args, HitList *out) {
    out->count = 0;
    for (int index = 0; index < reg->count; ++index) {
        const Runner *runner = &reg->items[index];
        if (srch_matches(runner, args)) {
            out->hits[out->count] = runner;
            out->count += 1;
        }
    }
    if (out->count > 1) {
        qsort(out->hits, (size_t)out->count, sizeof(out->hits[0]), cmp_filter);
    }
    if (args->has_top && out->count > args->top) {
        out->count = (int)args->top;
    }
}

void srch_leaderboard(const Registry *reg, int64_t top, HitList *out) {
    out->count = 0;
    for (int index = 0; index < reg->count; ++index) {
        out->hits[out->count] = &reg->items[index];
        out->count += 1;
    }
    if (out->count > 1) {
        qsort(out->hits, (size_t)out->count, sizeof(out->hits[0]), cmp_board);
    }
    if (top >= 0 && out->count > top) {
        out->count = (int)top;
    }
}
