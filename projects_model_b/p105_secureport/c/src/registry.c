#include "common.h"

static int reg_compare_ident(const void *left, const void *right) {
    const DomEntry *a = (const DomEntry *)left;
    const DomEntry *b = (const DomEntry *)right;
    return strcmp(a->ident, b->ident);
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

static bool reg_reserve(Registry *reg, size_t wanted) {
    if (wanted <= reg->capacity) return true;
    size_t capacity = reg->capacity == 0 ? 8 : reg->capacity * 2;
    while (capacity < wanted) capacity *= 2;
    DomEntry *items = realloc(reg->items, capacity * sizeof(DomEntry));
    if (items == NULL) return false;
    reg->items = items;
    reg->capacity = capacity;
    return true;
}

DomEntry *reg_get(Registry *reg, const char *ident) {
    for (size_t index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].ident, ident) == 0) return &reg->items[index];
    }
    return NULL;
}

bool reg_contains(const Registry *reg, const char *ident) {
    for (size_t index = 0; index < reg->count; index++) {
        if (strcmp(reg->items[index].ident, ident) == 0) return true;
    }
    return false;
}

bool reg_add(Registry *reg, const DomEntry *entry) {
    if (reg_contains(reg, entry->ident) || !reg_reserve(reg, reg->count + 1)) return false;
    reg->items[reg->count++] = *entry;
    return true;
}

bool reg_remove(Registry *reg, const char *ident) {
    DomEntry *entry = reg_get(reg, ident);
    if (entry == NULL || !entry->active) return false;
    entry->active = false;
    return true;
}

DomEntry *reg_all(const Registry *reg, size_t *count) {
    *count = reg->count;
    if (reg->count == 0) return NULL;
    DomEntry *rows = malloc(reg->count * sizeof(DomEntry));
    if (rows == NULL) {
        *count = 0;
        return NULL;
    }
    for (size_t index = 0; index < reg->count; index++) rows[index] = reg->items[index];
    qsort(rows, reg->count, sizeof(DomEntry), reg_compare_ident);
    return rows;
}

DomEntry *reg_active(const Registry *reg, size_t *count) {
    *count = 0;
    if (reg->count == 0) return NULL;
    DomEntry *rows = malloc(reg->count * sizeof(DomEntry));
    if (rows == NULL) return NULL;
    for (size_t index = 0; index < reg->count; index++) {
        if (reg->items[index].active) rows[(*count)++] = reg->items[index];
    }
    qsort(rows, *count, sizeof(DomEntry), reg_compare_ident);
    return rows;
}

bool reg_snapshot(const Registry *reg, DomEntry **rows, size_t *count) {
    DomEntry *copy = reg_all(reg, count);
    if (reg->count != 0 && copy == NULL) return false;
    *rows = copy;
    return true;
}

void reg_restore(Registry *reg, const DomEntry *rows, size_t count) {
    reg_free(reg);
    if (count == 0 || !reg_reserve(reg, count)) return;
    for (size_t index = 0; index < count; index++) reg->items[index] = rows[index];
    reg->count = count;
}

void reg_counters(const Registry *reg, int64_t *active, int64_t *blocked) {
    *active = 0;
    *blocked = 0;
    for (size_t index = 0; index < reg->count; index++) {
        if (!reg->items[index].active) continue;
        (*active)++;
        if (reg->items[index].risk >= 700) (*blocked)++;
    }
}
