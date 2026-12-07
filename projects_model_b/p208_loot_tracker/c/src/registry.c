#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
    reg->sequence = 0;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

Item *reg_find(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) == 0) return &reg->items[index];
    }
    return NULL;
}

bool reg_remove(Registry *reg, const char *id) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, id) != 0) continue;
        for (int slot = index; slot + 1 < reg->count; ++slot) {
            reg->items[slot] = reg->items[slot + 1];
        }
        reg->count -= 1;
        return true;
    }
    return false;
}

StatusCode reg_insert(Registry *reg, const Item *item) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->items[index].id, item->id) == 0) {
            reg->items[index] = *item;
            return ST_OK;
        }
    }
    if (reg->count >= DOM_CAPACITY) return ST_CAPACITY;
    reg->items[reg->count] = *item;
    reg->count += 1;
    return ST_OK;
}

int reg_ordered(const Registry *reg, Item *out) {
    int count = reg->count;
    for (int index = 0; index < count; ++index) out[index] = reg->items[index];
    for (int index = 1; index < count; ++index) {
        Item pivot = out[index];
        int slot = index - 1;
        while (slot >= 0 && strcmp(out[slot].id, pivot.id) > 0) {
            out[slot + 1] = out[slot];
            slot -= 1;
        }
        out[slot + 1] = pivot;
    }
    return count;
}

int64_t reg_total_units(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) total += reg->items[index].qty;
    return total;
}

int64_t reg_total_worth(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) total += reg->items[index].value;
    return total;
}

int64_t reg_expired(const Registry *reg, int64_t clock) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) {
        if (dom_status(&reg->items[index], clock) == DOM_STATUSES[1]) total += 1;
    }
    return total;
}
