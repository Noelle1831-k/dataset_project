#include "common.h"

static bool reg_reserve(Registry *reg, size_t needed) {
    if (needed <= reg->capacity) {
        return true;
    }
    size_t capacity = reg->capacity == 0 ? 8 : reg->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    Quest *items = (Quest *)realloc(reg->items, capacity * sizeof(Quest));
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->capacity = capacity;
    return true;
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

int reg_find(const Registry *reg, const char *id) {
    for (size_t index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return (int)index;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *reg, const Quest *quest) {
    if (reg_find(reg, quest->id) >= 0) {
        return ST_DUPLICATE;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return ST_BAD_ARG;
    }
    reg->items[reg->count] = *quest;
    reg->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Quest *quest) {
    int index = reg_find(reg, quest->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    reg->items[index] = *quest;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id, Quest *removed) {
    int index = reg_find(reg, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (removed != NULL) {
        *removed = reg->items[index];
    }
    for (size_t cursor = (size_t)index + 1; cursor < reg->count; ++cursor) {
        reg->items[cursor - 1] = reg->items[cursor];
    }
    reg->count -= 1;
    return ST_OK;
}
