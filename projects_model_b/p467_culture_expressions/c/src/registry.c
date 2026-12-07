#include "common.h"

static int cmp_ident(const void *left, const void *right) {
    const Expression *a = (const Expression *)left;
    const Expression *b = (const Expression *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *reg) {
    reg->count = 0;
}

int reg_size(const Registry *reg) {
    return reg->count;
}

Expression *reg_find(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    }
    return NULL;
}

const Expression *reg_find_const(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) return &reg->items[i];
    }
    return NULL;
}

bool reg_contains(const Registry *reg, const char *id) {
    return reg_find_const(reg, id) != NULL;
}

bool reg_add(Registry *reg, const Expression *expr) {
    if (reg_contains(reg, expr->id) || reg->count >= MAX_REG) return false;
    reg->items[reg->count++] = *expr;
    return true;
}

bool reg_replace(Registry *reg, const Expression *expr) {
    Expression *slot = reg_find(reg, expr->id);
    if (slot == NULL) return false;
    *slot = *expr;
    return true;
}

bool reg_remove(Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            memmove(&reg->items[i], &reg->items[i + 1],
                    (size_t)(reg->count - i - 1) * sizeof(Expression));
            --reg->count;
            return true;
        }
    }
    return false;
}

Expression *reg_snapshot(const Registry *reg, int *count) {
    Expression *copy = NULL;
    *count = reg->count;
    if (reg->count == 0) return NULL;
    copy = (Expression *)malloc((size_t)reg->count * sizeof(Expression));
    if (copy != NULL) memcpy(copy, reg->items, (size_t)reg->count * sizeof(Expression));
    return copy;
}

void reg_restore(Registry *reg, const Expression *items, int count) {
    reg->count = count;
    if (count > 0 && items != NULL) memcpy(reg->items, items, (size_t)count * sizeof(Expression));
}

int reg_ordered(const Registry *reg, Expression *out) {
    int i;
    for (i = 0; i < reg->count; ++i) out[i] = reg->items[i];
    qsort(out, (size_t)reg->count, sizeof(Expression), cmp_ident);
    return reg->count;
}
