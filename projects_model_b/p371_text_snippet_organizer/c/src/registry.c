#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->last_seq = 0;
}

int64_t reg_next_seq(Registry *registry) {
    registry->last_seq += 1;
    return registry->last_seq;
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const Snippet *item) {
    if (reg_find(registry, item->id) >= 0) {
        return ST_EXISTS;
    }
    if (registry->count >= MAX_RECORDS) {
        return ST_FULL;
    }
    registry->items[registry->count] = *item;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Snippet *item) {
    int index = reg_find(registry, item->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    registry->items[index] = *item;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id, Snippet *old) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *old = registry->items[index];
    for (int cursor = index; cursor + 1 < registry->count; ++cursor) {
        registry->items[cursor] = registry->items[cursor + 1];
    }
    registry->count -= 1;
    return ST_OK;
}

StatusCode reg_restore(Registry *registry, const Snippet *item) {
    int index = reg_find(registry, item->id);
    if (index >= 0) {
        registry->items[index] = *item;
        return ST_OK;
    }
    if (registry->count >= MAX_RECORDS) {
        return ST_FULL;
    }
    registry->items[registry->count] = *item;
    registry->count += 1;
    return ST_OK;
}
