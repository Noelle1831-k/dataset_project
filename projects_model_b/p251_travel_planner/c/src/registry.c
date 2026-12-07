#include "common.h"

static bool grow(Registry *reg, int want) {
    int cap = reg->cap == 0 ? 8 : reg->cap;
    Route *items;
    while (cap < want) {
        cap *= 2;
    }
    items = (Route *)realloc(reg->items, (size_t)cap * sizeof(Route));
    if (items == NULL) {
        return false;
    }
    reg->items = items;
    reg->cap = cap;
    return true;
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->cap = 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

bool reg_has(const Registry *reg, const char *id) {
    int index;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

Route *reg_get(Registry *reg, const char *id) {
    int index;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Route *route) {
    if (reg_has(reg, route->id)) {
        return ST_DUPLICATE;
    }
    if (!grow(reg, reg->count + 1)) {
        return ST_EMPTY;
    }
    reg->items[reg->count] = *route;
    reg->count++;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, const Route *route) {
    Route *slot = reg_get(reg, route->id);
    if (slot == NULL) {
        return ST_NOT_FOUND;
    }
    *slot = *route;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id) {
    int index;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            int tail = reg->count - index - 1;
            if (tail > 0) {
                memmove(&reg->items[index], &reg->items[index + 1],
                        (size_t)tail * sizeof(Route));
            }
            reg->count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_snapshot(const Registry *reg, Route **rows, int *count) {
    Route *copy = NULL;
    if (reg->count > 0) {
        copy = (Route *)malloc((size_t)reg->count * sizeof(Route));
        if (copy == NULL) {
            return ST_EMPTY;
        }
        memcpy(copy, reg->items, (size_t)reg->count * sizeof(Route));
    }
    *rows = copy;
    *count = reg->count;
    return ST_OK;
}

StatusCode reg_load(Registry *reg, const Route *rows, int count) {
    if (!grow(reg, count)) {
        return ST_EMPTY;
    }
    if (count > 0 && rows != NULL) {
        memcpy(reg->items, rows, (size_t)count * sizeof(Route));
    }
    reg->count = count;
    return ST_OK;
}

void reg_mode_counts(const Registry *reg, int64_t counts[MODE_COUNT]) {
    int index;
    for (index = 0; index < MODE_COUNT; index++) {
        counts[index] = 0;
    }
    for (index = 0; index < reg->count; index++) {
        counts[(int)reg->items[index].mode] += 1;
    }
}
