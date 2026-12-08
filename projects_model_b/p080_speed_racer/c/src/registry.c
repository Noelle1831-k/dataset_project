#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const Racer *a = (const Racer *)left;
    const Racer *b = (const Racer *)right;
    return strcmp(a->id, b->id);
}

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

int reg_count(const Registry *registry) {
    return registry->count;
}

Racer *reg_find(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Racer *racer) {
    if (reg_find(registry, racer->id) != NULL) return ST_EXISTS;
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Racer *grown = (Racer *)realloc(registry->items, (size_t)next * sizeof(Racer));
        if (grown == NULL) return ST_BAD_ARG;
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count] = *racer;
    registry->count++;
    return ST_OK;
}

Racer *reg_snapshot(Registry *registry, int *count) {
    *count = registry->count;
    if (registry->count == 0) return NULL;
    Racer *copy = (Racer *)malloc((size_t)registry->count * sizeof(Racer));
    if (copy == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(copy, registry->items, (size_t)registry->count * sizeof(Racer));
    qsort(copy, (size_t)registry->count, sizeof(Racer), compare_ids);
    return copy;
}

void reg_restore(Registry *registry, const Racer *records, int count) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    if (count <= 0) return;
    Racer *copy = (Racer *)malloc((size_t)count * sizeof(Racer));
    if (copy == NULL) return;
    memcpy(copy, records, (size_t)count * sizeof(Racer));
    registry->items = copy;
    registry->count = count;
    registry->capacity = count;
}
