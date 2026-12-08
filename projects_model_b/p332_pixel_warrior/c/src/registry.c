#include "common.h"

void reg_reset(Registry *reg, int64_t level) {
    reg->count = 0;
    for (int64_t eid = 1; eid <= dom_wave_size(level); eid += 1) {
        if (reg->count >= MAX_ENEMIES) {
            break;
        }
        reg->items[reg->count] = dom_make_enemy(eid, level);
        reg->count += 1;
    }
}

void reg_load(Registry *reg, const Enemy *items, int count) {
    if (count > MAX_ENEMIES) {
        count = MAX_ENEMIES;
    }
    if (count < 0) {
        count = 0;
    }
    memcpy(reg->items, items, sizeof(Enemy) * (size_t)count);
    reg->count = count;
}

Enemy *reg_get(Registry *reg, int64_t eid) {
    for (int i = 0; i < reg->count; i += 1) {
        if (reg->items[i].id == eid) {
            return &reg->items[i];
        }
    }
    return NULL;
}

void reg_snapshot(const Registry *reg, Enemy *out, int *count) {
    memcpy(out, reg->items, sizeof(Enemy) * (size_t)reg->count);
    *count = reg->count;
}

int reg_alive_count(const Registry *reg) {
    int alive = 0;
    for (int i = 0; i < reg->count; i += 1) {
        if (reg->items[i].alive) {
            alive += 1;
        }
    }
    return alive;
}
