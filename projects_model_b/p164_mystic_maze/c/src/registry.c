#include "common.h"

int reg_find(const Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; i++) {
        if (strcmp(reg->heroes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Hero *reg_at(Registry *reg, int index) {
    return &reg->heroes[index];
}

bool reg_has(const Registry *reg, const char *id) {
    return reg_find(reg, id) >= 0;
}

bool reg_add(Registry *reg, const Hero *hero) {
    if (reg->count >= MAX_HEROES) {
        return false;
    }
    reg->heroes[reg->count] = *hero;
    reg->count++;
    return true;
}

void reg_copy_all(const Registry *reg, Hero *out) {
    for (int i = 0; i < reg->count; i++) {
        out[i] = reg->heroes[i];
    }
}

void reg_restore(Registry *reg, const Frame *frame) {
    for (int i = 0; i < frame->count; i++) {
        reg->heroes[i] = frame->heroes[i];
    }
    reg->count = frame->count;
}
