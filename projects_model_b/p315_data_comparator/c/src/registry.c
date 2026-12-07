#include "common.h"

DomDataset *reg_find(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_contains(Registry *registry, const char *ident) {
    return reg_find(registry, ident) != NULL;
}

DomDataset *reg_add(Registry *registry, const char *ident, int ncols) {
    if (registry->count >= registry->capacity) {
        const int next_capacity = registry->capacity == 0 ? 4 : registry->capacity * 2;
        DomDataset *grown = (DomDataset *)realloc(
            registry->items, (size_t)next_capacity * sizeof(DomDataset));
        if (grown == NULL) {
            return NULL;
        }
        registry->items = grown;
        registry->capacity = next_capacity;
    }
    DomDataset *dataset = &registry->items[registry->count];
    dom_init(dataset, ident, ncols);
    registry->count += 1;
    return dataset;
}

int reg_total_rows(Registry *registry) {
    int total = 0;
    for (int index = 0; index < registry->count; index += 1) {
        total += registry->items[index].nrows;
    }
    return total;
}
