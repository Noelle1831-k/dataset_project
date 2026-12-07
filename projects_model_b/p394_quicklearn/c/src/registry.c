#include "common.h"

bool reg_init(Registry *registry) {
    registry->cap = 8;
    registry->len = 0;
    registry->items = (Entity *)malloc(registry->cap * sizeof(Entity));
    return registry->items != NULL;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

Entity *reg_find(Registry *registry, const char *id) {
    size_t index = 0;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Entity *entry) {
    Entity *grown = NULL;
    if (reg_find(registry, entry->id) != NULL) return ST_CONFLICT;
    if (registry->len == registry->cap) {
        size_t next_cap = registry->cap * 2;
        grown = (Entity *)realloc(registry->items, next_cap * sizeof(Entity));
        if (grown == NULL) return ST_BAD_ARG;
        registry->items = grown;
        registry->cap = next_cap;
    }
    registry->items[registry->len] = *entry;
    registry->len += 1;
    return ST_OK;
}

bool reg_replace(Registry *registry, const Entity *entry) {
    Entity *found = reg_find(registry, entry->id);
    if (found == NULL) return false;
    *found = *entry;
    return true;
}

bool reg_remove(Registry *registry, const char *id, Entity *out) {
    size_t index = 0;
    for (index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            *out = registry->items[index];
            registry->items[index] = registry->items[registry->len - 1];
            registry->len -= 1;
            return true;
        }
    }
    return false;
}

size_t reg_size(const Registry *registry) {
    return registry->len;
}

size_t reg_category_count(const Registry *registry) {
    size_t count = 0;
    size_t index = 0;
    size_t previous = 0;
    bool seen = false;
    for (index = 0; index < registry->len; ++index) {
        seen = false;
        for (previous = 0; previous < index; ++previous) {
            if (strcmp(registry->items[previous].category,
                       registry->items[index].category) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) count += 1;
    }
    return count;
}
