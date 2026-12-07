#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) return index;
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const Territory *entity) {
    if (reg_find(registry, entity->id) >= 0) return ST_DUP;
    if (registry->count >= MAX_TERR) return ST_BAD_ARG;
    registry->items[registry->count] = *entity;
    registry->count++;
    registry->total_registered++;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Territory *entity) {
    int index = reg_find(registry, entity->id);
    if (index < 0) return ST_NOT_FOUND;
    registry->items[index] = *entity;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    if (index < 0) return ST_NOT_FOUND;
    for (int move = index; move + 1 < registry->count; move++) {
        registry->items[move] = registry->items[move + 1];
    }
    registry->count--;
    registry->total_removed++;
    return ST_OK;
}

size_t reg_count(const Registry *registry) {
    return (size_t)registry->count;
}
