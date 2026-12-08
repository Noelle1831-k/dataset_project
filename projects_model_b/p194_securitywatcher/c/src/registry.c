#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->next_seq = 1;
}

int reg_take_seq(Registry *registry) {
    int seq = registry->next_seq;
    registry->next_seq += 1;
    return seq;
}

int reg_find(const Registry *registry, const char *id) {
    int index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

bool reg_add(Registry *registry, const Entity *entity) {
    if (registry->count >= SW_MAX_ENTITIES ||
        reg_find(registry, entity->id) >= 0) {
        return false;
    }
    dom_clone_entity(&registry->items[registry->count], entity);
    registry->count += 1;
    return true;
}

bool reg_put(Registry *registry, const Entity *entity) {
    int index = reg_find(registry, entity->id);
    if (index >= 0) {
        dom_clone_entity(&registry->items[index], entity);
        return true;
    }
    if (registry->count >= SW_MAX_ENTITIES) {
        return false;
    }
    dom_clone_entity(&registry->items[registry->count], entity);
    registry->count += 1;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    int cursor;
    if (index < 0) {
        return false;
    }
    for (cursor = index; cursor + 1 < registry->count; ++cursor) {
        registry->items[cursor] = registry->items[cursor + 1];
    }
    registry->count -= 1;
    return true;
}

Entity *reg_get(Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

int reg_count_status(const Registry *registry, const char *status) {
    int index;
    int total = 0;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].status, status) == 0) {
            total += 1;
        }
    }
    return total;
}
