#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_add(Registry *registry, const Canvas *canvas) {
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Canvas *grown = (Canvas *)realloc(registry->items, (size_t)next * sizeof(Canvas));
        if (grown == NULL) {
            return false;
        }
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count] = *canvas;
    registry->count += 1;
    return true;
}

Canvas *reg_get(Registry *registry, const char *id) {
    for (int idx = 0; idx < registry->count; idx += 1) {
        if (strcmp(registry->items[idx].id, id) == 0) {
            return &registry->items[idx];
        }
    }
    return NULL;
}

const Canvas *reg_get_const(const Registry *registry, const char *id) {
    for (int idx = 0; idx < registry->count; idx += 1) {
        if (strcmp(registry->items[idx].id, id) == 0) {
            return &registry->items[idx];
        }
    }
    return NULL;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_patterned_count(const Registry *registry) {
    int total = 0;
    for (int idx = 0; idx < registry->count; idx += 1) {
        if (registry->items[idx].has_pattern) {
            total += 1;
        }
    }
    return total;
}

RegistrySnapshot reg_snapshot(const Registry *registry) {
    RegistrySnapshot snapshot;
    snapshot.count = registry->count;
    snapshot.capacity = registry->count;
    snapshot.items = NULL;
    if (registry->count > 0) {
        snapshot.items = (Canvas *)malloc((size_t)registry->count * sizeof(Canvas));
        if (snapshot.items == NULL) {
            snapshot.count = 0;
            snapshot.capacity = 0;
            return snapshot;
        }
        memcpy(snapshot.items, registry->items, (size_t)registry->count * sizeof(Canvas));
    }
    return snapshot;
}

void reg_snapshot_free(RegistrySnapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
    snapshot->capacity = 0;
}

void reg_restore(Registry *registry, const RegistrySnapshot *snapshot) {
    free(registry->items);
    registry->items = NULL;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    if (snapshot->count > 0) {
        registry->items = (Canvas *)malloc((size_t)snapshot->count * sizeof(Canvas));
        if (registry->items == NULL) {
            registry->count = 0;
            registry->capacity = 0;
            return;
        }
        memcpy(registry->items, snapshot->items, (size_t)snapshot->count * sizeof(Canvas));
    }
}
