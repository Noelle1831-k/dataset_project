#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(Registry));
}

int reg_add(Registry *reg, const DomScale *scale) {
    if (scale == NULL || reg_has(reg, scale->id) || reg->count >= REG_MAX_SCALES) {
        return 0;
    }
    reg->scales[reg->count] = *scale;
    reg->count++;
    reg->insertions++;
    return 1;
}

DomScale *reg_get(Registry *reg, const char *sid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->scales[i].id, sid) == 0) {
            return &reg->scales[i];
        }
    }
    return NULL;
}

int reg_has(const Registry *reg, const char *sid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->scales[i].id, sid) == 0) {
            return 1;
        }
    }
    return 0;
}

int reg_values(Registry *reg, DomScale **out, int max) {
    int count = reg->count < max ? reg->count : max;
    for (int i = 0; i < count; i++) {
        out[i] = &reg->scales[i];
    }
    return count;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_pitch_total(const Registry *reg) {
    int total = 0;
    for (int i = 0; i < reg->count; i++) {
        total += reg->scales[i].count;
    }
    return total;
}
