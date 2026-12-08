#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

Pet *reg_find(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->pets[index].id, id) == 0) {
            return &reg->pets[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Pet *pet) {
    if (reg->count >= REGISTRY_CAP || reg_find(reg, pet->id) != NULL) {
        return false;
    }
    reg->pets[reg->count] = *pet;
    reg->count++;
    return true;
}

bool reg_replace(Registry *reg, const Pet *pet) {
    Pet *slot = reg_find(reg, pet->id);
    if (slot == NULL) {
        return false;
    }
    *slot = *pet;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->pets[index].id, id) != 0) {
            continue;
        }
        for (int later = index + 1; later < reg->count; later++) {
            reg->pets[later - 1] = reg->pets[later];
        }
        reg->count--;
        return true;
    }
    return false;
}

int64_t reg_total_sum(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; index++) {
        total += dom_total(&reg->pets[index]);
    }
    return total;
}

void reg_snapshot(const Registry *reg, Registry *out) {
    *out = *reg;
}

void reg_restore(Registry *reg, const Registry *snapshot) {
    *reg = *snapshot;
}
