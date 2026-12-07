#include "common.h"

static int find_index(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

void reg_init(Registry *registry) {
    registry->count = 0;
}

StatusCode reg_add(Registry *registry, const Entity *entity) {
    if (find_index(registry, entity->id) >= 0) {
        return ST_DUP;
    }
    if (registry->count >= MAX_ITEMS) {
        return ST_FULL;
    }
    registry->items[registry->count] = *entity;
    ++registry->count;
    return ST_OK;
}

void reg_put(Registry *registry, const Entity *entity) {
    const int index = find_index(registry, entity->id);
    if (index >= 0) {
        registry->items[index] = *entity;
        return;
    }
    if (registry->count < MAX_ITEMS) {
        registry->items[registry->count] = *entity;
        ++registry->count;
    }
}

void reg_discard(Registry *registry, const char *id) {
    const int index = find_index(registry, id);
    if (index < 0) {
        return;
    }
    --registry->count;
    registry->items[index] = registry->items[registry->count];
}

bool reg_remove(Registry *registry, const char *id, Entity *out) {
    const int index = find_index(registry, id);
    if (index < 0) {
        return false;
    }
    *out = registry->items[index];
    --registry->count;
    registry->items[index] = registry->items[registry->count];
    return true;
}

Entity *reg_find(Registry *registry, const char *id) {
    const int index = find_index(registry, id);
    return index < 0 ? NULL : &registry->items[index];
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_values(const Registry *registry, Entity *out, int capacity) {
    int count = 0;
    while (count < registry->count && count < capacity) {
        out[count] = registry->items[count];
        ++count;
    }
    return count;
}
