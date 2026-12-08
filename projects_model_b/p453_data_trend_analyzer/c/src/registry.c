#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

Series *reg_find(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

Series *reg_create(Registry *registry, const char *ident, const char *label) {
    if (registry->count >= MAX_SERIES || reg_find(registry, ident) != NULL) {
        return NULL;
    }
    Series *series = &registry->items[registry->count];
    dom_init(series, ident, label);
    registry->count += 1;
    return series;
}

bool reg_remove(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, ident) != 0) { continue; }
        for (int cursor = index; cursor + 1 < registry->count; cursor += 1) {
            registry->items[cursor] = registry->items[cursor + 1];
        }
        registry->count -= 1;
        return true;
    }
    return false;
}

void reg_clear(Registry *registry) {
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

Series *reg_at(Registry *registry, int index) {
    if (index < 0 || index >= registry->count) { return NULL; }
    return &registry->items[index];
}

int64_t reg_point_total(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; index += 1) {
        total += (int64_t)registry->items[index].npoints;
    }
    return total;
}
