#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Entity *a = (const Entity *)left;
    const Entity *b = (const Entity *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int reg_size(const Registry *reg) {
    return reg->count;
}

bool reg_has(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return true;
    }
    return false;
}

Entity *reg_get(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    }
    return NULL;
}

bool reg_add(Registry *reg, const Entity *entity) {
    if (reg_has(reg, entity->id) || reg->count >= MAX_SERIES) return false;
    reg->items[reg->count] = *entity;
    reg->count += 1;
    reg->created += 1;
    reg->mutations += 1;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) != 0) continue;
        for (int j = i + 1; j < reg->count; ++j) reg->items[j - 1] = reg->items[j];
        reg->count -= 1;
        reg->deleted += 1;
        reg->mutations += 1;
        return true;
    }
    return false;
}

void reg_mark_mutation(Registry *reg) {
    reg->mutations += 1;
}

int reg_ordered(const Registry *reg, Entity *out) {
    for (int i = 0; i < reg->count; ++i) out[i] = reg->items[i];
    qsort(out, (size_t)reg->count, sizeof(Entity), compare_ids);
    return reg->count;
}

Registry *reg_clone(const Registry *reg) {
    Registry *copy = (Registry *)malloc(sizeof(Registry));
    if (copy == NULL) return NULL;
    memcpy(copy, reg, sizeof(Registry));
    return copy;
}

void reg_free(Registry *reg) {
    free(reg);
}

Entity *reg_create_series(Registry *reg, const char *id, const char *name,
                          int64_t baseline, int64_t threshold) {
    if (reg_has(reg, id)) return NULL;
    Entity entity = dom_make(id, name, baseline, threshold);
    if (!reg_add(reg, &entity)) return NULL;
    return reg_get(reg, id);
}
