#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Warlord *reg_find(Registry *reg, int64_t ident) {
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].ident == ident) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Warlord *entity) {
    if (reg->count >= WR_CAPACITY || reg_find(reg, entity->ident) != NULL) {
        return false;
    }
    reg->items[reg->count] = *entity;
    reg->count++;
    return true;
}

bool reg_remove(Registry *reg, int64_t ident) {
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].ident == ident) {
            int remaining = reg->count - index - 1;
            if (remaining > 0) {
                memmove(&reg->items[index], &reg->items[index + 1],
                        (size_t)remaining * sizeof(Warlord));
            }
            reg->count--;
            return true;
        }
    }
    return false;
}

bool reg_replace(Registry *reg, const Warlord *entity) {
    Warlord *existing = reg_find(reg, entity->ident);
    if (existing == NULL) {
        return false;
    }
    *existing = *entity;
    return true;
}

int reg_count(const Registry *reg) {
    return reg->count;
}

int reg_active_count(const Registry *reg) {
    int total = 0;
    for (int index = 0; index < reg->count; index++) {
        if (reg->items[index].active) {
            total++;
        }
    }
    return total;
}

bool reg_has_capacity(const Registry *reg) {
    return reg->count < WR_CAPACITY;
}
