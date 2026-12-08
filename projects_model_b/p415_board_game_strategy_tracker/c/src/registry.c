#include "common.h"

Strategy *reg_find(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    }
    return NULL;
}

int reg_add(Registry *reg, const Strategy *item) {
    if (reg->count >= MAX_STRATS) { lex_fail("RANGE"); return 0; }
    reg->items[reg->count] = *item;
    reg->count += 1;
    return 1;
}

int reg_count(Registry *reg) {
    return reg->count;
}

int reg_total_score(Registry *reg) {
    int total = 0, i;
    for (i = 0; i < reg->count; ++i) total += reg->items[i].score;
    return total;
}
