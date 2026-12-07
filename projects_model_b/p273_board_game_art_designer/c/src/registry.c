#include "common.h"

bool reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    return true;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

static bool reg_reserve(Registry *registry) {
    if (registry->count < registry->capacity) return true;
    size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
    Asset *items = (Asset *)realloc(registry->items, next * sizeof(Asset));
    if (items == NULL) return false;
    registry->items = items;
    registry->capacity = next;
    return true;
}

StatusCode reg_add(Registry *registry, const Asset *asset) {
    if (reg_find(registry, asset->id) != NULL) return ST_CONFLICT;
    if (!reg_reserve(registry)) return ST_BAD_ARG;
    registry->items[registry->count] = *asset;
    registry->count += 1;
    return ST_OK;
}

Asset *reg_find(Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
    }
    return NULL;
}

void reg_put(Registry *registry, const Asset *asset) {
    Asset *existing = reg_find(registry, asset->id);
    if (existing != NULL) { *existing = *asset; return; }
    if (reg_reserve(registry)) {
        registry->items[registry->count] = *asset;
        registry->count += 1;
    }
}

bool reg_remove(Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            for (size_t j = i + 1; j < registry->count; ++j) registry->items[j - 1] = registry->items[j];
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

static int compare_id(const void *left, const void *right) {
    const Asset *a = (const Asset *)left;
    const Asset *b = (const Asset *)right;
    return strcmp(a->id, b->id);
}

Asset *reg_all_sorted(const Registry *registry, size_t *count) {
    *count = registry->count;
    if (registry->count == 0) return NULL;
    Asset *copy = (Asset *)malloc(registry->count * sizeof(Asset));
    if (copy == NULL) { *count = 0; return NULL; }
    memcpy(copy, registry->items, registry->count * sizeof(Asset));
    qsort(copy, registry->count, sizeof(Asset), compare_id);
    return copy;
}
