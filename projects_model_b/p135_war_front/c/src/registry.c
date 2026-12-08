#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof *reg);
}

void reg_free(Registry *reg) {
    free(reg->units);
    reg->units = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

Unit *reg_find(Registry *reg, const char *uid) {
    for (int64_t i = 0; i < reg->count; i++) {
        if (strcmp(reg->units[i].uid, uid) == 0) {
            return &reg->units[i];
        }
    }
    return NULL;
}

const Unit *reg_find_const(const Registry *reg, const char *uid) {
    for (int64_t i = 0; i < reg->count; i++) {
        if (strcmp(reg->units[i].uid, uid) == 0) {
            return &reg->units[i];
        }
    }
    return NULL;
}

static bool reg_reserve(Registry *reg, int64_t needed) {
    if (needed <= reg->capacity) {
        return true;
    }
    int64_t cap = reg->capacity < 16 ? 16 : reg->capacity;
    while (cap < needed) {
        cap *= 2;
        if (cap > WF_MAX_UNITS) {
            cap = WF_MAX_UNITS;
        }
    }
    Unit *grown = (Unit *)realloc(reg->units, (size_t)cap * sizeof(Unit));
    if (grown == NULL) {
        return false;
    }
    reg->units = grown;
    reg->capacity = cap;
    return true;
}

bool reg_add(Registry *reg, const Unit *unit) {
    if (reg_find(reg, unit->uid) != NULL) {
        return false;
    }
    if (reg->count >= WF_MAX_UNITS) {
        return false;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return false;
    }
    reg->units[reg->count] = *unit;
    reg->count++;
    reg->registered++;
    return true;
}

void reg_note_destroyed(Registry *reg) {
    reg->destroyed++;
}

int reg_record_snapshot(const Registry *reg, Snapshot *snap) {
    snap->units = NULL;
    snap->count = reg->count;
    snap->registered = reg->registered;
    snap->destroyed = reg->destroyed;
    if (reg->count == 0) {
        return 1;
    }
    size_t bytes = (size_t)reg->count * sizeof(Unit);
    Unit *copy = (Unit *)malloc(bytes);
    if (copy == NULL) {
        snap->count = 0;
        return 0;
    }
    memcpy(copy, reg->units, bytes);
    snap->units = copy;
    return 1;
}

void reg_restore(Registry *reg, Snapshot *snap) {
    free(reg->units);
    reg->units = snap->units;
    reg->count = snap->count;
    reg->capacity = snap->count;
    reg->registered = snap->registered;
    reg->destroyed = snap->destroyed;
    snap->units = NULL;
    snap->count = 0;
}
