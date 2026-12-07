#include "common.h"

void reg_init(Registry *reg) {
    reg->count = 0;
}

Snapshot reg_snapshot(const Registry *reg) {
    Snapshot snapshot;
    snapshot.count = reg->count;
    if (reg->count > 0) {
        memcpy(snapshot.items, reg->items, reg->count * sizeof(Product));
    }
    return snapshot;
}

void reg_restore(Registry *reg, const Snapshot *snapshot) {
    reg->count = snapshot->count;
    if (snapshot->count > 0) {
        memcpy(reg->items, snapshot->items, snapshot->count * sizeof(Product));
    }
}

StatusCode reg_add(Registry *reg, const Product *product) {
    if (reg_get(reg, product->pid) != NULL) {
        return ST_EXISTS;
    }
    if (reg->count >= REG_CAP) {
        return ST_BAD_ARG;
    }
    reg->items[reg->count] = *product;
    reg->count++;
    return ST_OK;
}

StatusCode reg_put(Registry *reg, const Product *product) {
    Product *slot = reg_get(reg, product->pid);
    if (slot == NULL) {
        return ST_NOT_FOUND;
    }
    *slot = *product;
    return ST_OK;
}

StatusCode reg_remove(Registry *reg, const char *pid) {
    for (size_t index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].pid, pid) == 0) {
            for (size_t move = index; move + 1 < reg->count; move++) {
                reg->items[move] = reg->items[move + 1];
            }
            reg->count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

Product *reg_get(Registry *reg, const char *pid) {
    for (size_t index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].pid, pid) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

const Product *reg_get_const(const Registry *reg, const char *pid) {
    for (size_t index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].pid, pid) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

size_t reg_count(const Registry *reg) {
    return reg->count;
}

size_t reg_in_stock_count(const Registry *reg) {
    size_t total = 0;
    for (size_t index = 0; index < reg->count; index++) {
        if (reg->items[index].stock > 0) {
            total++;
        }
    }
    return total;
}

int64_t reg_total_value(const Registry *reg) {
    int64_t total = 0;
    for (size_t index = 0; index < reg->count; index++) {
        total += reg->items[index].price * reg->items[index].stock;
    }
    return total;
}
