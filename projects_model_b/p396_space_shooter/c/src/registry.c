#include "common.h"

void reg_reset(Registry *reg, const Ship *ship) {
    reg->ship = *ship;
    reg->enemy_count = 0;
    reg->spawned = 0;
    reg->initialized = true;
}

bool reg_add(Registry *reg, const Enemy *enemy) {
    if (reg->enemy_count >= MAX_ENEMIES || reg_find(reg, enemy->ident) != NULL) {
        return false;
    }
    reg->enemies[reg->enemy_count] = *enemy;
    reg->enemy_count += 1;
    reg->spawned += 1;
    return true;
}

Enemy *reg_find(Registry *reg, const char *ident) {
    for (int i = 0; i < reg->enemy_count; ++i) {
        if (strcmp(reg->enemies[i].ident, ident) == 0) {
            return &reg->enemies[i];
        }
    }
    return NULL;
}

int reg_active_count(const Registry *reg) {
    int active = 0;
    for (int i = 0; i < reg->enemy_count; ++i) {
        if (strcmp(reg->enemies[i].status, "active") == 0) {
            active += 1;
        }
    }
    return active;
}

void reg_counters(const Registry *reg, int *active, int *destroyed) {
    *active = reg_active_count(reg);
    *destroyed = reg->spawned - *active;
}

void reg_copy(Registry *dst, const Registry *src) {
    *dst = *src;
}
