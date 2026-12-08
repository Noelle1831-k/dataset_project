#include "common.h"

static int rank_order(const void *left, const void *right)
{
    const Shape *a = (const Shape *)left;
    const Shape *b = (const Shape *)right;
    int64_t area_a = dom_area(a);
    int64_t area_b = dom_area(b);
    if (area_a != area_b) { return area_a > area_b ? -1 : 1; }
    if (a->fill != b->fill) { return a->fill > b->fill ? -1 : 1; }
    if (a->id < b->id) { return -1; }
    if (a->id > b->id) { return 1; }
    return 0;
}

int srch_filter(const Registry *reg, const char *kind, int limit,
                ShapeList *selected, int64_t *total)
{
    ShapeList all;
    int index;
    int64_t matched = 0;
    selected->count = 0;
    reg_all(reg, &all);
    for (index = 0; index < all.count; ++index) {
        const Shape *shape = &all.items[index];
        if (strcmp(shape->kind, kind) != 0) { continue; }
        matched += 1;
        if (selected->count < limit) {
            selected->items[selected->count] = *shape;
            selected->count += 1;
        }
    }
    *total = matched;
    return selected->count;
}

int srch_leaderboard(const Registry *reg, int count, ShapeList *selected)
{
    ShapeList all;
    int limit;
    reg_all(reg, &all);
    qsort(all.items, (size_t)all.count, sizeof(Shape), rank_order);
    limit = count < all.count ? count : all.count;
    selected->count = limit;
    if (limit > 0) {
        memcpy(selected->items, all.items, sizeof(Shape) * (size_t)limit);
    }
    return limit;
}
