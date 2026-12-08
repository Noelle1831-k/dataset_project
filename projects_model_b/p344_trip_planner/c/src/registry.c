#include "common.h"

static StatusCode reg_reserve(Registry *registry, size_t wanted) {
    if (wanted <= registry->capacity) return ST_OK;
    size_t capacity = registry->capacity == 0 ? 8 : registry->capacity * 2;
    while (capacity < wanted) capacity *= 2;
    Route *items = realloc(registry->items, capacity * sizeof(Route));
    if (items == NULL) return ST_EMPTY;
    registry->items = items;
    registry->capacity = capacity;
    return ST_OK;
}

StatusCode reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    return reg_reserve(registry, 8);
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

int reg_find(const Registry *registry, const char *id) {
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return (int)i;
    }
    return -1;
}

int reg_contains(const Registry *registry, const char *id) {
    return reg_find(registry, id) >= 0;
}

StatusCode reg_put(Registry *registry, const Route *route) {
    int index = reg_find(registry, route->id);
    if (index >= 0) {
        registry->items[index] = *route;
        return ST_OK;
    }
    if (reg_reserve(registry, registry->count + 1) != ST_OK) return ST_EMPTY;
    registry->items[registry->count++] = *route;
    return ST_OK;
}

int reg_remove(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    if (index < 0) return 0;
    for (size_t i = (size_t)index + 1; i < registry->count; ++i) {
        registry->items[i - 1] = registry->items[i];
    }
    registry->count--;
    return 1;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_cost(const Registry *registry) {
    int64_t total = 0;
    for (size_t i = 0; i < registry->count; ++i) total += registry->items[i].cost;
    return total;
}

int64_t reg_total_duration(const Registry *registry) {
    int64_t total = 0;
    for (size_t i = 0; i < registry->count; ++i) total += registry->items[i].duration;
    return total;
}

int64_t reg_max_distance(const Registry *registry) {
    int64_t largest = 0;
    for (size_t i = 0; i < registry->count; ++i) {
        if (registry->items[i].distance > largest) largest = registry->items[i].distance;
    }
    return largest;
}
