#include "common.h"

static bool passes_filter(const Squad *squad, const SquadFilter *filter) {
    if (filter->has_type && strcmp(squad->unit, filter->type) != 0) return false;
    if (filter->has_stance && strcmp(squad->stance, filter->stance) != 0) return false;
    if (filter->has_sector && squad->sector != filter->sector) return false;
    if (filter->has_min && squad->strength < filter->min_strength) return false;
    if (filter->has_max && squad->strength > filter->max_strength) return false;
    return true;
}

int srch_precedes(const Squad *left, const Squad *right, const char *mode) {
    if (strcmp(mode, "name") == 0) return strcmp(left->id, right->id) < 0;
    if (strcmp(mode, "strength") == 0) {
        if (left->strength != right->strength) return left->strength > right->strength;
        return strcmp(left->id, right->id) < 0;
    }
    {
        int64_t left_score = dom_score(left);
        int64_t right_score = dom_score(right);
        if (left_score != right_score) return left_score > right_score;
        if (left->strength != right->strength) return left->strength > right->strength;
        return strcmp(left->id, right->id) < 0;
    }
}

SquadList srch_query(const Squad *all, size_t count, const SquadFilter *filter,
                     const char *mode, bool has_top, int top) {
    SquadList list;
    size_t idx;
    list.items = NULL;
    list.len = 0;
    if (count == 0) return list;
    list.items = (Squad *)malloc(count * sizeof(Squad));
    if (list.items == NULL) return list;
    for (idx = 0; idx < count; idx++) {
        if (passes_filter(&all[idx], filter)) {
            list.items[list.len] = all[idx];
            list.len++;
        }
    }
    for (idx = 1; idx < list.len; idx++) {
        Squad key = list.items[idx];
        size_t pos = idx;
        while (pos > 0 && srch_precedes(&key, &list.items[pos - 1], mode)) {
            list.items[pos] = list.items[pos - 1];
            pos--;
        }
        list.items[pos] = key;
    }
    if (has_top && top >= 0 && (size_t)top < list.len) list.len = (size_t)top;
    return list;
}
