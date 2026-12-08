#include "common.h"

static int compare_color_id(const void *left, const void *right) {
    const Color *a = (const Color *)left;
    const Color *b = (const Color *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    reg->count = 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

bool reg_has(const Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, ident) == 0) {
            return true;
        }
    }
    return false;
}

Color *reg_find(Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, ident) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Color *color) {
    if (reg_has(reg, color->id)) {
        return ST_DUPLICATE;
    }
    if (reg->count >= REG_CAP) {
        return ST_EMPTY;
    }
    reg->items[reg->count] = *color;
    ++reg->count;
    return ST_OK;
}

StatusCode reg_update(Registry *reg, const Color *color) {
    Color *found = reg_find(reg, color->id);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    *found = *color;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, ident) == 0) {
            if (index + 1 < reg->count) {
                memmove(&reg->items[index], &reg->items[index + 1],
                        (size_t)(reg->count - index - 1) * sizeof(Color));
            }
            --reg->count;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_copy(const Registry *reg, Color *dest, int *count) {
    for (int index = 0; index < reg->count; ++index) {
        dest[index] = reg->items[index];
    }
    *count = reg->count;
}

void reg_values(const Registry *reg, Color *dest, int *count) {
    reg_copy(reg, dest, count);
    qsort(dest, (size_t)*count, sizeof(Color), compare_color_id);
}

void reg_restore(Registry *reg, const Color *items, int count) {
    if (count > REG_CAP) {
        count = REG_CAP;
    }
    for (int index = 0; index < count; ++index) {
        reg->items[index] = items[index];
    }
    reg->count = count;
}
