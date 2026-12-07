#include "common.h"

Trip *reg_find(Registry *reg, const char *id) {
    int index = 0;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *reg, const Trip *trip) {
    if (reg_find(reg, trip->id) != NULL) {
        return ST_DUP;
    }
    if (reg->count >= REG_MAX) {
        return ST_RANGE;
    }
    reg->items[reg->count] = *trip;
    reg->count++;
    return ST_OK;
}

StatusCode reg_put(Registry *reg, const Trip *trip) {
    Trip *slot = reg_find(reg, trip->id);
    if (slot != NULL) {
        *slot = *trip;
        return ST_OK;
    }
    return reg_add(reg, trip);
}

bool reg_remove(Registry *reg, const char *id) {
    int index = 0;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            int shift = 0;
            for (shift = index; shift + 1 < reg->count; shift++) {
                reg->items[shift] = reg->items[shift + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

int64_t reg_count_mode(const Registry *reg, int mode) {
    int64_t total = 0;
    int index = 0;
    for (index = 0; index < reg->count; index++) {
        if (reg->items[index].mode == mode) {
            total++;
        }
    }
    return total;
}

void reg_totals(const Registry *reg, int64_t *days, int64_t *budget) {
    int index = 0;
    *days = 0;
    *budget = 0;
    for (index = 0; index < reg->count; index++) {
        *days += reg->items[index].days;
        *budget += reg->items[index].budget;
    }
}
