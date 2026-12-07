#include "common.h"

void reg_reset(Registry *registry) {
    registry->count = 0;
}

bool reg_add(Registry *registry, Building item) {
    if (registry->count >= TOWN_MAX_BUILDINGS) {
        return false;
    }
    registry->items[registry->count++] = item;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            if (index + 1 < registry->count) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (size_t)(registry->count - index - 1) * sizeof(Building));
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

Building *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_occupied(const Registry *registry, i64 x, i64 y) {
    for (int index = 0; index < registry->count; index++) {
        if (registry->items[index].x == x && registry->items[index].y == y) {
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

static int compare_ids(const void *left, const void *right) {
    const Building *a = left;
    const Building *b = right;
    return strcmp(a->id, b->id);
}

void reg_all(const Registry *registry, Building *rows, int *count) {
    for (int index = 0; index < registry->count; index++) {
        rows[index] = registry->items[index];
    }
    *count = registry->count;
    qsort(rows, (size_t)*count, sizeof(Building), compare_ids);
}

void reg_restore(Registry *registry, const Building *rows, int count) {
    registry->count = 0;
    for (int index = 0; index < count && index < TOWN_MAX_BUILDINGS; index++) {
        registry->items[index] = rows[index];
    }
    registry->count = count < TOWN_MAX_BUILDINGS ? count : TOWN_MAX_BUILDINGS;
}
