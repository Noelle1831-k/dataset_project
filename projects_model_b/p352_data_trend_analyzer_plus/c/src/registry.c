#include "common.h"

Series *reg_find(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Series *reg_find_const(const Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Series *series) {
    if (reg_find(registry, series->id) != NULL) {
        return ST_DUP;
    }
    if (registry->count >= (size_t)MAX_SERIES) {
        return ST_LIMIT;
    }
    registry->items[registry->count] = *series;
    registry->count += 1;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            size_t move;
            for (move = index + 1; move < registry->count; ++move) {
                registry->items[move - 1] = registry->items[move];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_points(const Registry *registry) {
    int64_t total = 0;
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        total += (int64_t)registry->items[index].n;
    }
    return total;
}
