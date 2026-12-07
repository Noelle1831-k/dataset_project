#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    registry->count = 0;
    registry->revision = 0;
}

StatusCode reg_add(Registry *registry, const Scale *scale) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, scale->id) == 0) {
            return ST_EXISTS;
        }
    }
    if (registry->count >= MAX_SCALES) {
        return ST_FULL;
    }
    dom_copy_scale(&registry->items[registry->count], scale);
    registry->count++;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Scale *scale) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, scale->id) == 0) {
            dom_copy_scale(&registry->items[index], scale);
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_remove(Registry *registry, const char *scale_id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, scale_id) == 0) {
            for (int move = index; move + 1 < registry->count; move++) {
                dom_copy_scale(&registry->items[move],
                               &registry->items[move + 1]);
            }
            registry->count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

const Scale *reg_get(const Registry *registry, const char *scale_id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, scale_id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

void reg_export(const Registry *registry, Registry *snapshot) {
    *snapshot = *registry;
}

void reg_load(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}
