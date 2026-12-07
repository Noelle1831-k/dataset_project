#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_find_index(const Registry *registry, const char *identifier) {
    int index;
    for (index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, identifier) == 0) {
            return index;
        }
    }
    return -1;
}

const Receipt *reg_find(const Registry *registry, const char *identifier) {
    int index = reg_find_index(registry, identifier);
    return index < 0 ? NULL : &registry->items[index];
}

const char *reg_at(const Registry *registry, int index) {
    return registry->items[index].id;
}

StatusCode reg_add(Registry *registry, const Receipt *receipt) {
    if (reg_find_index(registry, receipt->id) >= 0) {
        return ST_EXISTS;
    }
    if (registry->count >= MAX_RECEIPTS) {
        return ST_EMPTY;
    }
    registry->items[registry->count] = *receipt;
    registry->count++;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Receipt *receipt) {
    int index = reg_find_index(registry, receipt->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    registry->items[index] = *receipt;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *identifier) {
    int index = reg_find_index(registry, identifier);
    int cursor;
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    for (cursor = index; cursor + 1 < registry->count; cursor++) {
        registry->items[cursor] = registry->items[cursor + 1];
    }
    registry->count--;
    return ST_OK;
}

void reg_snapshot(const Registry *source, Registry *target) {
    *target = *source;
}
