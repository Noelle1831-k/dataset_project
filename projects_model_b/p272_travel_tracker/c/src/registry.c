#include "common.h"

static int trip_id_compare(const void *left, const void *right) {
    const Trip *a = (const Trip *)left;
    const Trip *b = (const Trip *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    registry->count = 0;
}

Trip *reg_get(Registry *registry, const char *id) {
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->trips[i].id, id) == 0) return &registry->trips[i];
    }
    return NULL;
}

const Trip *reg_get_const(const Registry *registry, const char *id) {
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->trips[i].id, id) == 0) return &registry->trips[i];
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Trip *trip) {
    if (reg_get_const(registry, trip->id) != NULL) return ST_EXISTS;
    if (registry->count >= REGISTRY_CAP) return ST_EMPTY;
    registry->trips[registry->count++] = *trip;
    return ST_OK;
}

int reg_remove(Registry *registry, const char *id, Trip *removed) {
    int i;
    for (i = 0; i < registry->count; i++) {
        if (strcmp(registry->trips[i].id, id) == 0) {
            if (removed != NULL) *removed = registry->trips[i];
            registry->trips[i] = registry->trips[registry->count - 1];
            registry->count--;
            return 1;
        }
    }
    return 0;
}

void reg_replace(Registry *registry, const Trip *trip) {
    Trip *current = reg_get(registry, trip->id);
    if (current != NULL) {
        *current = *trip;
    } else if (registry->count < REGISTRY_CAP) {
        registry->trips[registry->count++] = *trip;
    }
}

void reg_restore(Registry *registry, const char *id, const Trip *snapshot) {
    if (snapshot == NULL) {
        (void)reg_remove(registry, id, NULL);
    } else {
        reg_replace(registry, snapshot);
    }
}

int reg_all(const Registry *registry, Trip *out) {
    int i;
    for (i = 0; i < registry->count; i++) out[i] = registry->trips[i];
    qsort(out, (size_t)registry->count, sizeof(Trip), trip_id_compare);
    return registry->count;
}

int reg_count(const Registry *registry) {
    return registry->count;
}
