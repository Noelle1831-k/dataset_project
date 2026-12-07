#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_add(Registry *registry, const Mission *mission) {
    if (registry->count == registry->capacity) {
        const size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Mission *rows = (Mission *)realloc(registry->items, next * sizeof(Mission));
        if (rows == NULL) return false;
        registry->items = rows;
        registry->capacity = next;
    }
    registry->items[registry->count] = *mission;
    ++registry->count;
    return true;
}

Mission *reg_find(Registry *registry, const char *mid) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].mid, mid) == 0) return &registry->items[index];
    }
    return NULL;
}

const Mission *reg_find_const(const Registry *registry, const char *mid) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].mid, mid) == 0) return &registry->items[index];
    }
    return NULL;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

Mission *reg_snapshot(const Registry *registry, size_t *count) {
    *count = registry->count;
    if (registry->count == 0) return NULL;
    Mission *rows = (Mission *)malloc(registry->count * sizeof(Mission));
    if (rows == NULL) return NULL;
    for (size_t index = 0; index < registry->count; ++index) rows[index] = registry->items[index];
    return rows;
}

bool reg_restore(Registry *registry, const Mission *rows, size_t count) {
    Mission *replacement = NULL;
    if (count > 0) {
        replacement = (Mission *)malloc(count * sizeof(Mission));
        if (replacement == NULL) return false;
        for (size_t index = 0; index < count; ++index) replacement[index] = rows[index];
    }
    free(registry->items);
    registry->items = replacement;
    registry->count = count;
    registry->capacity = count;
    return true;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}
