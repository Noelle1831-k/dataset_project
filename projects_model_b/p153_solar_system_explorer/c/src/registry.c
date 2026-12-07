#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->next_seq = 1;
}

Entity *reg_find(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

const Entity *reg_find_const(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    return reg_find_const(registry, id) != NULL;
}

StatusCode reg_add(Registry *registry, const Entity *source) {
    if (registry->count >= MAX_ENTITIES) {
        return ST_BAD_ARG;
    }
    Entity *slot = &registry->items[registry->count];
    *slot = *source;
    slot->seq = registry->next_seq++;
    registry->count += 1;
    return ST_OK;
}

bool reg_replace(Registry *registry, const Entity *entity) {
    Entity *slot = reg_find(registry, entity->id);
    if (slot == NULL) {
        return false;
    }
    *slot = *entity;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            for (int j = i + 1; j < registry->count; ++j) {
                registry->items[j - 1] = registry->items[j];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_snapshot(const Registry *registry, Entity *out, int capacity) {
    int total = registry->count < capacity ? registry->count : capacity;
    for (int i = 0; i < total; ++i) {
        out[i] = registry->items[i];
    }
    return total;
}

int reg_child_count(const Registry *registry, const char *id) {
    int total = 0;
    for (int i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].parent, id) == 0) {
            total += 1;
        }
    }
    return total;
}

bool reg_is_descendant(const Registry *registry, const char *candidate, const char *ancestor) {
    char cursor[MAX_PARENT];
    snprintf(cursor, MAX_PARENT, "%s", candidate);
    int seen = 0;
    while (strcmp(cursor, "-") != 0) {
        if (strcmp(cursor, ancestor) == 0) {
            return true;
        }
        const Entity *node = reg_find_const(registry, cursor);
        if (node == NULL) {
            return false;
        }
        snprintf(cursor, MAX_PARENT, "%s", node->parent);
        seen += 1;
        if (seen > registry->count + 1) {
            return true;
        }
    }
    return false;
}
