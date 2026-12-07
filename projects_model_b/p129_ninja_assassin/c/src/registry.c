#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->registered_total = 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_index(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return i;
    }
    return -1;
}

const Target *reg_get(const Registry *reg, const char *id) {
    int index = reg_index(reg, id);
    return index < 0 ? NULL : &reg->items[index];
}

int reg_add(Registry *reg, const Target *target) {
    if (reg->count >= MAX_TARGETS) return 0;
    reg->items[reg->count] = *target;
    reg->count += 1;
    reg->registered_total += 1;
    return 1;
}

void reg_put(Registry *reg, const Target *target) {
    int index = reg_index(reg, target->id);
    if (index < 0) {
        if (reg->count < MAX_TARGETS) reg->items[reg->count++] = *target;
        return;
    }
    reg->items[index] = *target;
}

int reg_remove(Registry *reg, const char *id, Target *removed) {
    int index = reg_index(reg, id);
    if (index < 0) return 0;
    if (removed != NULL) *removed = reg->items[index];
    if (index + 1 < reg->count) {
        memmove(&reg->items[index], &reg->items[index + 1],
                (size_t)(reg->count - index - 1) * sizeof(Target));
    }
    reg->count -= 1;
    return 1;
}
