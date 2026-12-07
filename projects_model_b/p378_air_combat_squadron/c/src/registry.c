#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

Unit *reg_find(Registry *reg, const char *ident) {
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->units[index].ident, ident) == 0) return &reg->units[index];
    }
    return NULL;
}

int reg_add(Registry *reg, const Unit *unit) {
    if (reg->count >= MAX_UNITS || reg_find(reg, unit->ident) != NULL) return 0;
    reg->units[reg->count] = *unit;
    reg->count += 1;
    return 1;
}

static int reg_compare_units(const void *left, const void *right) {
    const Unit *a = *(const Unit *const *)left;
    const Unit *b = *(const Unit *const *)right;
    return strcmp(a->ident, b->ident);
}

int reg_ordered(Registry *reg, Unit **rows, int max_rows) {
    int count = reg->count < max_rows ? reg->count : max_rows;
    for (int index = 0; index < count; index++) rows[index] = &reg->units[index];
    qsort(rows, (size_t)count, sizeof(Unit *), reg_compare_units);
    return count;
}

void reg_counts(Registry *reg, int64_t out[3]) {
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    for (int index = 0; index < reg->count; index++) {
        if (strcmp(reg->units[index].status, "ACTIVE") == 0) out[0] += 1;
        else if (strcmp(reg->units[index].status, "DAMAGED") == 0) out[1] += 1;
        else out[2] += 1;
    }
}

void reg_clone(Registry *dst, const Registry *src) {
    *dst = *src;
}
