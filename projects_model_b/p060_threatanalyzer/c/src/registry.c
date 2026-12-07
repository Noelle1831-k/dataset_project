#include "common.h"

void reg_init(Registry *reg) { reg->count = 0; }

DomThreat *reg_find(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) return &reg->items[index];
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const DomThreat *threat) {
    if (reg_find(reg, threat->id) != NULL) return ST_EXISTS;
    if (reg->count >= REG_MAX) return ST_RANGE;
    reg->items[reg->count++] = *threat;
    return ST_OK;
}

StatusCode reg_put(Registry *reg, const DomThreat *threat) {
    DomThreat *found = reg_find(reg, threat->id);
    if (found != NULL) {
        *found = *threat;
        return ST_OK;
    }
    if (reg->count >= REG_MAX) return ST_RANGE;
    reg->items[reg->count++] = *threat;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            reg->items[index] = reg->items[reg->count - 1];
            reg->count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}
