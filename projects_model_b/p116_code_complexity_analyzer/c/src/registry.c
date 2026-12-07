#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

static bool reg_reserve(Registry *registry, size_t needed) {
    if (needed <= registry->capacity) return true;
    size_t capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
    while (capacity < needed) capacity *= 2;
    Record *items = (Record *)realloc(registry->items, capacity * sizeof(Record));
    if (items == NULL) return false;
    registry->items = items;
    registry->capacity = capacity;
    return true;
}

Record *reg_find(Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_insert(Registry *registry, const Record *record) {
    if (reg_find(registry, record->ident) != NULL) return false;
    if (!reg_reserve(registry, registry->count + 1)) return false;
    registry->items[registry->count] = *record;
    registry->count += 1;
    return true;
}

bool reg_put(Registry *registry, const Record *record) {
    Record *existing = reg_find(registry, record->ident);
    if (existing != NULL) {
        *existing = *record;
        return true;
    }
    return reg_insert(registry, record);
}

bool reg_discard(Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            if (index + 1 < registry->count) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (registry->count - index - 1) * sizeof(Record));
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

static int reg_compare(const void *left, const void *right) {
    const Record *a = (const Record *)left;
    const Record *b = (const Record *)right;
    return strcmp(a->ident, b->ident);
}

Record *reg_snapshot(const Registry *registry, size_t *out_count) {
    *out_count = registry->count;
    if (registry->count == 0) return NULL;
    Record *copy = (Record *)malloc(registry->count * sizeof(Record));
    if (copy == NULL) {
        *out_count = 0;
        return NULL;
    }
    memcpy(copy, registry->items, registry->count * sizeof(Record));
    qsort(copy, registry->count, sizeof(Record), reg_compare);
    return copy;
}
