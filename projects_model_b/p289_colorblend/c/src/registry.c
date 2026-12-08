#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

int reg_find(const Registry *registry, const char *ident) {
    int index;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

const Entity *reg_get(const Registry *registry, const char *ident) {
    int index = reg_find(registry, ident);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

const char *reg_add(Registry *registry, const Entity *entity) {
    if (reg_find(registry, entity->ident) >= 0) {
        return "EXISTS";
    }
    if (registry->count >= MAX_ENTITIES) {
        return "FULL";
    }
    registry->items[registry->count++] = *entity;
    return NULL;
}

const char *reg_replace(Registry *registry, const Entity *entity) {
    int index = reg_find(registry, entity->ident);
    if (index < 0) {
        return "NOT_FOUND";
    }
    registry->items[index] = *entity;
    return NULL;
}

const char *reg_remove(Registry *registry, const char *ident, Entity *removed) {
    int index = reg_find(registry, ident);
    int cursor;
    if (index < 0) {
        return "NOT_FOUND";
    }
    if (removed != NULL) {
        *removed = registry->items[index];
    }
    for (cursor = index; cursor + 1 < registry->count; cursor++) {
        registry->items[cursor] = registry->items[cursor + 1];
    }
    registry->count--;
    return NULL;
}

void reg_upsert(Registry *registry, const Entity *entity) {
    int index = reg_find(registry, entity->ident);
    if (index >= 0) {
        registry->items[index] = *entity;
    } else if (registry->count < MAX_ENTITIES) {
        registry->items[registry->count++] = *entity;
    }
}

void reg_drop(Registry *registry, const char *ident) {
    int index = reg_find(registry, ident);
    int cursor;
    if (index < 0) {
        return;
    }
    for (cursor = index; cursor + 1 < registry->count; cursor++) {
        registry->items[cursor] = registry->items[cursor + 1];
    }
    registry->count--;
}
