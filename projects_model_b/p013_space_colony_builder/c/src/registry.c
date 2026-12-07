#include "common.h"

void reg_init(Registry *reg) {
    reg->n = 0;
}

Colony *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->n; i++) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Colony *colony) {
    if (reg->n >= REG_CAP || reg_find(reg, colony->id) != NULL) {
        return false;
    }
    reg->items[reg->n] = *colony;
    reg->n++;
    return true;
}

bool reg_replace(Registry *reg, const Colony *colony) {
    Colony *slot = reg_find(reg, colony->id);
    if (slot == NULL) {
        return false;
    }
    *slot = *colony;
    return true;
}

int reg_count(const Registry *reg) {
    return reg->n;
}

Colony *reg_at(Registry *reg, int index) {
    if (index < 0 || index >= reg->n) {
        return NULL;
    }
    return &reg->items[index];
}
