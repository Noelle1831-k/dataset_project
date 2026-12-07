#include "common.h"

int srch_compare(const void *left, const void *right) {
    const Racer *a = (const Racer *)left;
    const Racer *b = (const Racer *)right;
    if (a->best < b->best) {
        return -1;
    }
    if (a->best > b->best) {
        return 1;
    }
    if (a->best_score > b->best_score) {
        return -1;
    }
    if (a->best_score < b->best_score) {
        return 1;
    }
    return strcmp(a->id, b->id);
}

void srch_filter(const RacerList *input, bool has_min_top, int64_t min_top, RacerList *out) {
    int index;
    out->count = 0;
    for (index = 0; index < input->count; index += 1) {
        const Racer *racer = &input->items[index];
        if (racer->best < 0) {
            continue;
        }
        if (has_min_top && racer->top < min_top) {
            continue;
        }
        out->items[out->count] = *racer;
        out->count += 1;
    }
}

void srch_rank(const RacerList *input, int64_t limit, bool has_min_top, int64_t min_top, RacerList *out) {
    RacerList picked;
    srch_filter(input, has_min_top, min_top, &picked);
    out->count = 0;
    if (limit <= 0) {
        return;
    }
    qsort(picked.items, (size_t)picked.count, sizeof(Racer), srch_compare);
    out->count = picked.count;
    if ((int64_t)out->count > limit) {
        out->count = (int)limit;
    }
    if (out->count > 0) {
        memcpy(out->items, picked.items, (size_t)out->count * sizeof(Racer));
    }
}
