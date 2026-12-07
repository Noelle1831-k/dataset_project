#include "common.h"

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
    reg->counter = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg_init(reg);
}

static bool reg_reserve(Registry *reg, int needed) {
    if (needed <= reg->capacity) return true;
    int capacity = reg->capacity ? reg->capacity * 2 : 8;
    while (capacity < needed) capacity *= 2;
    Verb *items = (Verb *)realloc(reg->items, (size_t)capacity * sizeof(Verb));
    if (items == NULL) return false;
    reg->items = items;
    reg->capacity = capacity;
    return true;
}

bool reg_add(Registry *reg, const Verb *verb) {
    if (reg_find(reg, verb->ident) != NULL) return false;
    if (!reg_reserve(reg, reg->count + 1)) return false;
    reg->items[reg->count] = *verb;
    reg->counter++;
    reg->items[reg->count].seq = reg->counter;
    reg->count++;
    return true;
}

Verb *reg_find(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].ident, ident) == 0) return &reg->items[i];
    }
    return NULL;
}

bool reg_remove(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].ident, ident) == 0) {
            reg->items[i] = reg->items[reg->count - 1];
            reg->count--;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

RegistrySnapshot reg_snapshot(const Registry *reg) {
    RegistrySnapshot snap;
    snap.items = NULL;
    snap.count = reg->count;
    snap.counter = reg->counter;
    if (reg->count > 0) {
        snap.items = (Verb *)malloc((size_t)reg->count * sizeof(Verb));
        if (snap.items != NULL) memcpy(snap.items, reg->items, (size_t)reg->count * sizeof(Verb));
        else snap.count = 0;
    }
    return snap;
}

void reg_snapshot_clear(RegistrySnapshot *snap) {
    free(snap->items);
    snap->items = NULL;
    snap->count = 0;
}

void reg_restore(Registry *reg, RegistrySnapshot *snap) {
    free(reg->items);
    reg->items = snap->items;
    reg->count = snap->count;
    reg->capacity = snap->count;
    reg->counter = snap->counter;
    snap->items = NULL;
}
