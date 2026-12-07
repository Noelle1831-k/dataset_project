#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

Celestial *reg_get(Registry *registry, const char *id) {
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) return &registry->items[i];
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) return true;
    }
    return false;
}

StatusCode reg_add(Registry *registry, const Celestial *object) {
    if (reg_contains(registry, object->id)) return ST_EXISTS;
    if (registry->count >= MAX_OBJECTS) return ST_CAPACITY;
    registry->items[registry->count++] = *object;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Celestial *object) {
    Celestial *slot = reg_get(registry, object->id);
    if (slot == NULL) return ST_NOT_FOUND;
    *slot = *object;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            registry->items[i] = registry->items[registry->count - 1];
            registry->count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

void reg_snapshot(Registry *target, const Registry *source) {
    *target = *source;
}

void reg_restore(Registry *target, const Registry *source) {
    *target = *source;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

void reg_kind_counts(const Registry *registry, int counts[KIND_COUNT]) {
    int i;
    for (i = 0; i < KIND_COUNT; i++) counts[i] = 0;
    for (i = 0; i < registry->count; i++) {
        const char *kind = registry->items[i].kind;
        if (strcmp(kind, "STAR") == 0) counts[0]++;
        else if (strcmp(kind, "PLANET") == 0) counts[1]++;
        else if (strcmp(kind, "GALAXY") == 0) counts[2]++;
        else if (strcmp(kind, "NEBULA") == 0) counts[3]++;
    }
}

int reg_north(const Registry *registry) {
    int i, north = 0;
    for (i = 0; i < registry->count; i++) {
        if (registry->items[i].dec > 0) north++;
    }
    return north;
}
