#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
    memset(reg->items, 0, sizeof(reg->items));
}

int reg_count(const Registry *reg) {
    return reg->count;
}

Experience *reg_find(Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].ident, ident) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_has(const Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

bool reg_add(Registry *reg, const Experience *exp) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].ident, exp->ident) == 0) {
            reg->items[index] = *exp;
            return true;
        }
    }
    if (reg->count >= MAX_ENTRIES) {
        return false;
    }
    reg->items[reg->count] = *exp;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].ident, ident) == 0) {
            for (int shift = index; shift + 1 < reg->count; shift++) {
                reg->items[shift] = reg->items[shift + 1];
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

int reg_collect(Registry *reg, Experience **out, int cap) {
    int total = 0;
    for (int index = 0; index < reg->count && total < cap; index++) {
        out[total] = &reg->items[index];
        total++;
    }
    return total;
}
