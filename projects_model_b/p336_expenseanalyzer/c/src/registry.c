#include "common.h"

static bool reg_reserve(Registry *reg, size_t needed) {
    Expense *grown;
    size_t capacity;
    if (reg->capacity >= needed) {
        return true;
    }
    capacity = reg->capacity == 0 ? 16 : reg->capacity * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Expense *)realloc(reg->items, capacity * sizeof(Expense));
    if (grown == NULL) {
        return false;
    }
    reg->items = grown;
    reg->capacity = capacity;
    return true;
}

void reg_init(Registry *reg) {
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

void reg_free(Registry *reg) {
    free(reg->items);
    reg->items = NULL;
    reg->count = 0;
    reg->capacity = 0;
}

size_t reg_size(const Registry *reg) {
    return reg->count;
}

Expense *reg_find(const Registry *reg, const char *id) {
    size_t index;
    for (index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].id, id) == 0) {
            return &reg->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *reg, const Expense *expense) {
    if (reg_find(reg, expense->id) != NULL) {
        return false;
    }
    if (!reg_reserve(reg, reg->count + 1)) {
        return false;
    }
    reg->items[reg->count] = *expense;
    reg->count++;
    return true;
}

bool reg_put(Registry *reg, const Expense *expense) {
    Expense *found = reg_find(reg, expense->id);
    if (found != NULL) {
        *found = *expense;
        return true;
    }
    return reg_add(reg, expense);
}

bool reg_remove(Registry *reg, const char *id) {
    Expense *found = reg_find(reg, id);
    size_t index;
    if (found == NULL) {
        return false;
    }
    index = (size_t)(found - reg->items);
    if (index + 1 < reg->count) {
        reg->items[index] = reg->items[reg->count - 1];
    }
    reg->count--;
    return true;
}

Expense *reg_snapshot(const Registry *reg, size_t *count) {
    Expense *copy = NULL;
    *count = reg->count;
    if (reg->count == 0) {
        return NULL;
    }
    copy = (Expense *)malloc(reg->count * sizeof(Expense));
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, reg->items, reg->count * sizeof(Expense));
    return copy;
}

void reg_restore(Registry *reg, Expense *items, size_t count) {
    free(reg->items);
    reg->items = items;
    reg->count = count;
    reg->capacity = count;
}
