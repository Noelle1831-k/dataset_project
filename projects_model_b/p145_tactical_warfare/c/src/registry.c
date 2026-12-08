#include "common.h"

void reg_initialize(Registry *reg, int width, int height) {
    memset(reg, 0, sizeof(*reg));
    reg->initialized = true;
    reg->width = width;
    reg->height = height;
}

void reg_add(Registry *reg, const Unit *unit) {
    if (reg->count < MAX_UNITS) {
        reg->units[reg->count] = *unit;
        reg->count += 1;
    }
}

Unit *reg_get(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->units[index].id, id) == 0) {
            return &reg->units[index];
        }
    }
    return NULL;
}

bool reg_full(const Registry *reg) {
    return reg->count >= MAX_UNITS;
}

int reg_side_index(const char *side) {
    if (side != NULL && strcmp(side, "blue") == 0) {
        return 0;
    }
    if (side != NULL && strcmp(side, "red") == 0) {
        return 1;
    }
    return -1;
}

Unit *reg_occupant_at(Registry *reg, int x, int y, const char *exclude) {
    for (int index = 0; index < reg->count; ++index) {
        Unit *unit = &reg->units[index];
        if (strcmp(unit->status, "active") == 0 && unit->x == x && unit->y == y &&
            (exclude == NULL || strcmp(unit->id, exclude) != 0)) {
            return unit;
        }
    }
    return NULL;
}

int reg_active_count(const Registry *reg, const char *side) {
    int count = 0;
    for (int index = 0; index < reg->count; ++index) {
        const Unit *unit = &reg->units[index];
        if (strcmp(unit->status, "active") == 0 &&
            (side == NULL || strcmp(unit->side, side) == 0)) {
            count += 1;
        }
    }
    return count;
}
