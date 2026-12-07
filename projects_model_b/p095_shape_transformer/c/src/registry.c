#include "common.h"

static int reg_compare_id(const void *left, const void *right) {
    const Shape *a = (const Shape *)left;
    const Shape *b = (const Shape *)right;
    return strcmp(a->ident, b->ident);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Shape *reg_get(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].ident, ident) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Shape *shape) {
    if (reg->count >= REG_MAX || reg_get(reg, shape->ident) != NULL) {
        return false;
    }
    reg->items[reg->count] = *shape;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].ident, ident) == 0) {
            for (int j = i; j + 1 < reg->count; ++j) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_ordered(Registry *reg, Shape *out, int capacity) {
    const int usable = reg->count < capacity ? reg->count : capacity;
    for (int i = 0; i < usable; ++i) {
        out[i] = reg->items[i];
    }
    qsort(out, (size_t)usable, sizeof(Shape), reg_compare_id);
    return usable;
}

void reg_restore(Registry *reg, const Shape *items, int count) {
    const int usable = count < REG_MAX ? count : REG_MAX;
    for (int i = 0; i < usable; ++i) {
        reg->items[i] = items[i];
    }
    reg->count = usable;
}
