/* Sorted dynamic array registry and aggregate counters. */
#include "common.h"

static int reg_index(const Registry *reg, const char *uid) {
    for (int index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->units[index].uid, uid) == 0) {
            return index;
        }
    }
    return -1;
}

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->cap = 8;
    reg->units = (Unit *)malloc(sizeof(Unit) * (size_t)reg->cap);
    if (reg->units == NULL) {
        reg->cap = 0;
    }
}

void reg_free(Registry *reg) {
    free(reg->units);
    reg->units = NULL;
    reg->count = 0;
    reg->cap = 0;
}

void reg_clear(Registry *reg) {
    reg->count = 0;
}

int reg_add(Registry *reg, const Unit *unit) {
    int position = 0;
    if (reg_index(reg, unit->uid) >= 0) {
        return 0;
    }
    if (reg->count == reg->cap) {
        int next = reg->cap == 0 ? 8 : reg->cap * 2;
        Unit *grown = (Unit *)realloc(reg->units, sizeof(Unit) * (size_t)next);
        if (grown == NULL) {
            return 0;
        }
        reg->units = grown;
        reg->cap = next;
    }
    while (position < reg->count &&
           strcmp(reg->units[position].uid, unit->uid) < 0) {
        position += 1;
    }
    if (position < reg->count) {
        memmove(&reg->units[position + 1], &reg->units[position],
                sizeof(Unit) * (size_t)(reg->count - position));
    }
    reg->units[position] = *unit;
    reg->count += 1;
    return 1;
}

Unit *reg_get(Registry *reg, const char *uid) {
    int index = reg_index(reg, uid);
    return index < 0 ? NULL : &reg->units[index];
}

Unit *reg_at(Registry *reg, int index) {
    if (index < 0 || index >= reg->count) {
        return NULL;
    }
    return &reg->units[index];
}

int reg_remove(Registry *reg, const char *uid) {
    int index = reg_index(reg, uid);
    if (index < 0) {
        return 0;
    }
    if (index + 1 < reg->count) {
        memmove(&reg->units[index], &reg->units[index + 1],
                sizeof(Unit) * (size_t)(reg->count - index - 1));
    }
    reg->count -= 1;
    return 1;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

long long reg_total_upkeep(const Registry *reg) {
    long long total = 0;
    for (int index = 0; index < reg->count; index += 1) {
        total += reg->units[index].upkeep;
    }
    return total;
}

long long reg_total_power(const Registry *reg) {
    long long total = 0;
    for (int index = 0; index < reg->count; index += 1) {
        total += reg->units[index].power;
    }
    return total;
}

long long reg_count_status(const Registry *reg, Posture status) {
    long long total = 0;
    for (int index = 0; index < reg->count; index += 1) {
        if (reg->units[index].status == status) {
            total += 1;
        }
    }
    return total;
}

void reg_restore(Registry *reg, const Unit *units, int count) {
    if (count > reg->cap) {
        Unit *grown = (Unit *)realloc(reg->units, sizeof(Unit) * (size_t)count);
        if (grown == NULL) {
            return;
        }
        reg->units = grown;
        reg->cap = count;
    }
    if (count > 0) {
        memcpy(reg->units, units, sizeof(Unit) * (size_t)count);
    }
    reg->count = count;
}
