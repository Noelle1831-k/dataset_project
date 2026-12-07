#include "common.h"

static int srch_id_compare(const void *left, const void *right) {
    const Building *a = (const Building *)left;
    const Building *b = (const Building *)right;
    return strcmp(a->id, b->id);
}

static int srch_rank_compare(const void *left, const void *right) {
    const Building *a = (const Building *)left;
    const Building *b = (const Building *)right;
    int64_t sa = dom_building_score(a);
    int64_t sb = dom_building_score(b);
    if (sa != sb) return sa > sb ? -1 : 1;
    return strcmp(a->id, b->id);
}

int srch_filter(const Registry *reg, const char *kind, int min_level,
                Building *out, int capacity) {
    int index = 0;
    int count = 0;
    for (index = 0; index < reg->nbuild && count < capacity; index++) {
        const Building *item = &reg->buildings[index];
        if (kind != NULL && strcmp(item->type, kind) != 0) continue;
        if (item->level < min_level) continue;
        out[count++] = *item;
    }
    if (count > 1) qsort(out, (size_t)count, sizeof(Building), srch_id_compare);
    return count;
}

int srch_rank(const Registry *reg, int top, Building *out, int capacity) {
    int index = 0;
    int count = 0;
    for (index = 0; index < reg->nbuild && count < capacity; index++) {
        out[count++] = reg->buildings[index];
    }
    if (count > 1) qsort(out, (size_t)count, sizeof(Building), srch_rank_compare);
    if (count > top) count = top;
    return count;
}

int srch_range(const Registry *reg, int low_level, int high_level,
               Building *out, int capacity) {
    int index = 0;
    int count = 0;
    for (index = 0; index < reg->nbuild && count < capacity; index++) {
        const Building *item = &reg->buildings[index];
        if (item->level >= low_level && item->level <= high_level) out[count++] = *item;
    }
    return count;
}
