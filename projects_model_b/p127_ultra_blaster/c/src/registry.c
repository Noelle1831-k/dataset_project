#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

bool reg_add(Registry *reg, const DomEnemy *enemy) {
    if (reg->count >= REG_MAX || reg_contains(reg, enemy->id)) {
        return false;
    }
    reg->items[reg->count] = *enemy;
    reg->count += 1;
    return true;
}

DomEnemy *reg_get(Registry *reg, const char *id) {
    int index;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *reg, const char *id) {
    int index;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

int reg_ordered(const Registry *reg, DomEnemy *out) {
    int index;
    int cursor;
    for (index = 0; index < reg->count; index += 1) {
        out[index] = reg->items[index];
    }
    for (index = 1; index < reg->count; index += 1) {
        DomEnemy held = out[index];
        cursor = index;
        while (cursor > 0 && strcmp(out[cursor - 1].id, held.id) > 0) {
            out[cursor] = out[cursor - 1];
            cursor -= 1;
        }
        out[cursor] = held;
    }
    return reg->count;
}

int64_t reg_size(const Registry *reg) {
    return (int64_t)reg->count;
}

int64_t reg_alive(const Registry *reg) {
    int index;
    int64_t total = 0;
    for (index = 0; index < reg->count; index += 1) {
        if (reg->items[index].hull > 0) {
            total += 1;
        }
    }
    return total;
}

void reg_restore(Registry *reg, const DomEnemy *items, int count) {
    int index;
    reg->count = 0;
    for (index = 0; index < count && index < REG_MAX; index += 1) {
        reg->items[index] = items[index];
        reg->count += 1;
    }
}
