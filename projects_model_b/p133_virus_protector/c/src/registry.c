#include "common.h"

static int compare_id(const void *left, const void *right) {
    const Threat *a = (const Threat *)left;
    const Threat *b = (const Threat *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    reg->size = 0;
}

bool reg_add(Registry *reg, const Threat *item) {
    if (reg->size >= MAX_ITEMS || reg_find(reg, item->id) != NULL) {
        return false;
    }
    reg->items[reg->size] = *item;
    ++reg->size;
    return true;
}

void reg_replace(Registry *reg, const Threat *item) {
    Threat *found = reg_find(reg, item->id);
    if (found != NULL) {
        *found = *item;
    } else {
        reg_add(reg, item);
    }
}

bool reg_remove(Registry *reg, const char *id) {
    int index = 0;
    while (index < reg->size) {
        if (strcmp(reg->items[index].id, id) == 0) {
            for (int move = index; move + 1 < reg->size; ++move) {
                reg->items[move] = reg->items[move + 1];
            }
            --reg->size;
            return true;
        }
        ++index;
    }
    return false;
}

Threat *reg_find(Registry *reg, const char *id) {
    int index = 0;
    while (index < reg->size) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
        ++index;
    }
    return NULL;
}

int reg_size(const Registry *reg) {
    return reg->size;
}

int reg_sorted(Registry *reg, Threat *out) {
    for (int index = 0; index < reg->size; ++index) {
        out[index] = reg->items[index];
    }
    qsort(out, (size_t)reg->size, sizeof(Threat), compare_id);
    return reg->size;
}

void reg_counts(const Registry *reg, int64_t *total, int64_t *active,
                int64_t *quarantined) {
    *total = (int64_t)reg->size;
    *active = 0;
    for (int index = 0; index < reg->size; ++index) {
        if (!reg->items[index].quarantined) ++*active;
    }
    *quarantined = *total - *active;
}
