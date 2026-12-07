#include "common.h"

static bool matches(const Province *province, const FilterSet *filters) {
    if (filters->has_owner && strcmp(province->owner, filters->owner) != 0) return false;
    if (filters->has_terrain && strcmp(province->terrain, filters->terrain) != 0) return false;
    if (filters->has_status && strcmp(dom_status(province), filters->status) != 0) return false;
    if (filters->has_min_garrison && province->garrison < filters->min_garrison) return false;
    return true;
}

static int compare_provinces(const void *left, const void *right) {
    const Province *a = (const Province *)left;
    const Province *b = (const Province *)right;
    return a->index < b->index ? -1 : (a->index > b->index ? 1 : 0);
}

int srch_filter(const Registry *registry, const FilterSet *filters, Province *out, int max_results) {
    int count = 0;
    for (int i = 0; i < registry->province_count && count < max_results; i++) {
        if (matches(&registry->provinces[i], filters)) out[count++] = registry->provinces[i];
    }
    qsort(out, (size_t)count, sizeof(Province), compare_provinces);
    return count;
}

static int compare_ranks(const void *left, const void *right) {
    const OwnerRank *a = (const OwnerRank *)left;
    const OwnerRank *b = (const OwnerRank *)right;
    if (a->score != b->score) return a->score > b->score ? -1 : 1;
    return strcmp(a->owner, b->owner);
}

int srch_rankings(const Registry *registry, OwnerRank *out, int max_results) {
    char names[MAX_OWNERS][MAX_ID];
    int owners = reg_owner_names(registry, names, MAX_OWNERS);
    int count = 0;
    for (int index = 0; index < owners && count < max_results; index++) {
        OwnerRank *row = &out[count++];
        memset(row, 0, sizeof(*row));
        snprintf(row->owner, sizeof(row->owner), "%s", names[index]);
        for (int i = 0; i < registry->province_count; i++) {
            const Province *province = &registry->provinces[i];
            if (strcmp(province->owner, row->owner) != 0) continue;
            row->provinces++;
            row->garrison += province->garrison;
            row->score += province->value * 10;
        }
        for (int i = 0; i < registry->army_count; i++) {
            const Army *army = &registry->armies[i];
            if (strcmp(army->owner, row->owner) != 0) continue;
            row->armies++;
            row->strength += army->strength;
            row->score += army->strength * 3;
        }
        row->score += row->provinces * 2;
    }
    qsort(out, (size_t)count, sizeof(OwnerRank), compare_ranks);
    return count;
}

int srch_top(int count, int top) {
    if (top == 0 || top > count) return count;
    return top;
}
