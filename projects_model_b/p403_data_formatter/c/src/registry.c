#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    size_t i;
    for (i = 0; i < registry->count; i++) {
        dom_free(&registry->items[i]);
    }
    free(registry->items);
    reg_init(registry);
}

Dataset *reg_find(Registry *registry, const char *id) {
    size_t i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, Dataset *dataset) {
    size_t capacity;
    Dataset *grown;
    if (reg_find(registry, dataset->id) != NULL) {
        return ST_BAD_ARG;
    }
    if (registry->count == registry->capacity) {
        capacity = registry->capacity == 0 ? 4 : registry->capacity * 2;
        grown = (Dataset *)realloc(registry->items, capacity * sizeof(Dataset));
        if (grown == NULL) {
            return ST_MEMORY;
        }
        registry->items = grown;
        registry->capacity = capacity;
    }
    registry->items[registry->count] = *dataset;
    memset(dataset, 0, sizeof(*dataset));
    registry->count++;
    return ST_OK;
}

Dataset *reg_at(Registry *registry, size_t index) {
    if (index >= registry->count) {
        return NULL;
    }
    return &registry->items[index];
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}
