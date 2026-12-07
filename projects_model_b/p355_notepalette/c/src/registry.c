#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->count = 0;
}

int reg_add(Registry *reg, const Palette *palette) {
    if (reg->count >= MAX_PALETTES) return 0;
    reg->items[reg->count] = *palette;
    reg->count++;
    return 1;
}

Palette *reg_get(Registry *reg, const char *pid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].pid, pid) == 0) return &reg->items[i];
    }
    return NULL;
}

int reg_has(const Registry *reg, const char *pid) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->items[i].pid, pid) == 0) return 1;
    }
    return 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int64_t reg_total_colors(const Registry *reg) {
    int64_t total = 0;
    for (int i = 0; i < reg->count; i++) total += reg->items[i].count;
    return total;
}
