#include "common.h"

void reg_clear(Registry *reg, int64_t capacity) {
    reg->count = 0;
    reg->capacity = capacity;
}

Unit *reg_find(Registry *reg, const char *eid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].eid, eid) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Unit *unit) {
    if (reg->count >= MAX_UNITS || (int64_t)reg->count >= reg->capacity) {
        return false;
    }
    reg->items[reg->count] = *unit;
    reg->count += 1;
    return true;
}

bool reg_remove(Registry *reg, const char *eid) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].eid, eid) == 0) {
            for (int j = i; j + 1 < reg->count; ++j) {
                reg->items[j] = reg->items[j + 1];
            }
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int64_t reg_capacity(const Registry *reg) {
    return reg->capacity;
}

bool reg_snapshot(const Registry *reg, Snapshot *snap) {
    snap->n = reg->count;
    snap->capacity = reg->capacity;
    snap->rows = NULL;
    if (reg->count > 0) {
        snap->rows = (Unit *)malloc((size_t)reg->count * sizeof(Unit));
        if (snap->rows == NULL) {
            return false;
        }
        memcpy(snap->rows, reg->items, (size_t)reg->count * sizeof(Unit));
    }
    return true;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    reg->count = snap->n;
    reg->capacity = snap->capacity;
    if (snap->n > 0) {
        memcpy(reg->items, snap->rows, (size_t)snap->n * sizeof(Unit));
    }
}

void reg_counts(const Registry *reg, int *total, int *active, int *kia) {
    *total = reg->count;
    *active = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].status == 0) {
            *active += 1;
        }
    }
    *kia = *total - *active;
}
