#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Envelope *reg_find(Registry *reg, const char *id) {
    size_t index;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Envelope *env) {
    if (reg->count >= MAX_ENVELOPES) {
        return false;
    }
    reg->items[reg->count] = *env;
    reg->count += 1;
    return true;
}

bool reg_drop(Registry *reg, const char *id) {
    size_t index;
    size_t shift;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(reg->items[index].id, id) == 0) {
            for (shift = index; shift + 1 < reg->count; shift += 1) {
                reg->items[shift] = reg->items[shift + 1];
            }
            reg->count -= 1;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

int64_t reg_total_limit(const Registry *reg) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < reg->count; index += 1) {
        total += reg->items[index].limit;
    }
    return total;
}

int64_t reg_total_spent(const Registry *reg) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < reg->count; index += 1) {
        total += reg->items[index].spent;
    }
    return total;
}

size_t reg_count_status(const Registry *reg, const char *status) {
    size_t total = 0;
    size_t index;
    for (index = 0; index < reg->count; index += 1) {
        if (strcmp(dom_status(&reg->items[index]), status) == 0) {
            total += 1;
        }
    }
    return total;
}

void reg_spent_values(const Registry *reg, int64_t *out) {
    size_t index;
    for (index = 0; index < reg->count; index += 1) {
        out[index] = reg->items[index].spent;
    }
}
