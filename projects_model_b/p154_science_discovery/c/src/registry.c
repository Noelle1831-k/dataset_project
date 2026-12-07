#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

bool reg_add(Registry *registry, const Entity *entity) {
    if (registry->count >= REG_CAP || reg_index(registry, entity->id) >= 0) return false;
    registry->items[registry->count] = *entity;
    registry->count += 1;
    return true;
}

Entity *reg_find(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
    }
    return NULL;
}

int reg_index(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) return i;
    }
    return -1;
}

void reg_put(Registry *registry, const Entity *entity) {
    int index = reg_index(registry, entity->id);
    if (index >= 0) registry->items[index] = *entity;
}

int reg_visible_count(const Registry *registry) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (registry->items[i].state != DOM_REMOVED) total += 1;
    }
    return total;
}
