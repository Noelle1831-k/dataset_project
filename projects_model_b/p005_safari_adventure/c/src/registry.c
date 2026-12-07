#include "common.h"

StatusCode reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    return ST_OK;
}

void reg_clear(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    reg_clear(registry);
}

bool reg_has(const Registry *registry, int64_t id) {
    for (int index = 0; index < registry->count; ++index) {
        if (registry->items[index].id == id) return true;
    }
    return false;
}

bool reg_add(Registry *registry, const Sighting *item) {
    if (reg_has(registry, item->id)) return false;
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Sighting *grown = (Sighting *)realloc(registry->items,
                                               (size_t)next * sizeof(Sighting));
        if (grown == NULL) return false;
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count++] = *item;
    return true;
}

Sighting *reg_get(Registry *registry, int64_t id) {
    for (int index = 0; index < registry->count; ++index) {
        if (registry->items[index].id == id) return &registry->items[index];
    }
    return NULL;
}

int64_t reg_total_value(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += dom_value(&registry->items[index]);
    }
    return total;
}

int64_t reg_conserved_count(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (registry->items[index].conservation > 0) ++total;
    }
    return total;
}

int64_t reg_photographed_count(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        if (registry->items[index].photos > 0) ++total;
    }
    return total;
}

void reg_restore(Registry *registry, const Sighting *items, int count) {
    reg_clear(registry);
    if (count <= 0) return;
    registry->items = (Sighting *)malloc((size_t)count * sizeof(Sighting));
    if (registry->items == NULL) return;
    memcpy(registry->items, items, (size_t)count * sizeof(Sighting));
    registry->count = count;
    registry->capacity = count;
}
