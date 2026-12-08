#include "common.h"

static int g_sort_by_id = 0;

static int compare_rows(const void *left, const void *right) {
    const Strategy *a = *(const Strategy * const *)left;
    const Strategy *b = *(const Strategy * const *)right;
    if (g_sort_by_id == 0 && a->score != b->score) return b->score - a->score;
    return strcmp(a->id, b->id);
}

static int matches(const Strategy *item, const FilterSpec *spec) {
    if (spec->has_arch && item->archetype != spec->arch) return 0;
    return item->score >= spec->min_score;
}

int srch_filter(Registry *reg, const FilterSpec *spec, Strategy **out) {
    Strategy *rows[MAX_STRATS];
    int count = 0, i;
    for (i = 0; i < reg->count; ++i) {
        if (matches(&reg->items[i], spec)) rows[count++] = &reg->items[i];
    }
    g_sort_by_id = spec->sort_by_id;
    qsort(rows, (size_t)count, sizeof(rows[0]), compare_rows);
    if (count > spec->limit) count = spec->limit;
    for (i = 0; i < count; ++i) out[i] = rows[i];
    return count;
}
