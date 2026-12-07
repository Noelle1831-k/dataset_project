#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Monster *reg_find(Registry *reg, int64_t id) {
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].id == id) return &reg->items[i];
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Monster *monster) {
    if (reg_find(reg, monster->id) != NULL || reg->count >= MAX_MONSTERS) return ST_DUP;
    reg->items[reg->count] = *monster;
    ++reg->count;
    return ST_OK;
}

void reg_snapshot(const Registry *reg, Snapshot *out) {
    memset(out, 0, sizeof(*out));
    out->count = reg->count;
    out->earned = reg->earned;
    if (reg->count > 0) {
        memcpy(out->items, reg->items, sizeof(Monster) * (size_t)reg->count);
    }
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    reg->count = snap->count;
    reg->earned = 0;
    if (snap->count > 0) {
        memcpy(reg->items, snap->items, sizeof(Monster) * (size_t)snap->count);
    }
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].defeated) reg->earned += reg->items[i].reward;
    }
}

int reg_defeated(const Registry *reg) {
    int count = 0;
    for (int i = 0; i < reg->count; ++i) count += reg->items[i].defeated;
    return count;
}
