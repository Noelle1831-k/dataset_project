#include "common.h"

static int shape_id_order(const void *left, const void *right)
{
    const Shape *a = (const Shape *)left;
    const Shape *b = (const Shape *)right;
    if (a->id < b->id) { return -1; }
    if (a->id > b->id) { return 1; }
    return 0;
}

StatusCode reg_add(Registry *reg, const Shape *shape)
{
    if (reg_find(reg, shape->id) != NULL) { return ST_DUPLICATE; }
    if (reg->count >= MAX_SHAPES) { return ST_FULL; }
    reg->items[reg->count] = *shape;
    reg->count += 1;
    return ST_OK;
}

Shape *reg_find(Registry *reg, int64_t id)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (reg->items[index].id == id) { return &reg->items[index]; }
    }
    return NULL;
}

const Shape *reg_find_const(const Registry *reg, int64_t id)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (reg->items[index].id == id) { return &reg->items[index]; }
    }
    return NULL;
}

StatusCode reg_remove(Registry *reg, int64_t id)
{
    int index;
    for (index = 0; index < reg->count; ++index) {
        if (reg->items[index].id == id) {
            if (index + 1 < reg->count) {
                memmove(&reg->items[index], &reg->items[index + 1],
                        sizeof(Shape) * (size_t)(reg->count - index - 1));
            }
            reg->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

int reg_all(const Registry *reg, ShapeList *out)
{
    out->count = reg->count;
    if (reg->count > 0) {
        memcpy(out->items, reg->items, sizeof(Shape) * (size_t)reg->count);
        qsort(out->items, (size_t)out->count, sizeof(Shape), shape_id_order);
    }
    return out->count;
}

void reg_snapshot(const Registry *reg, Registry *state)
{
    *state = *reg;
}

void reg_restore(Registry *reg, const Registry *state)
{
    *reg = *state;
}

void reg_counters(const Registry *reg, int64_t *count, int64_t *area,
                  int64_t *fill)
{
    int index;
    int64_t total_area = 0;
    int64_t total_fill = 0;
    for (index = 0; index < reg->count; ++index) {
        total_area += dom_area(&reg->items[index]);
        total_fill += reg->items[index].fill;
    }
    *count = (int64_t)reg->count;
    *area = total_area;
    *fill = total_fill;
}
