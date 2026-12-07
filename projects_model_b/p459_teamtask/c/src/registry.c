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

int reg_exists(const Registry *registry, const char *id) {
    for (int64_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) return 1;
    }
    return 0;
}

Task *reg_fetch(Registry *registry, const char *id) {
    for (int64_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

int reg_insert(Registry *registry, const Task *task) {
    if (registry->count == registry->capacity) {
        int64_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
        Task *grown = (Task *)realloc(registry->items, (size_t)next * sizeof(Task));
        if (grown == NULL) return 0;
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count++] = *task;
    return 1;
}

int reg_remove(Registry *registry, const char *id) {
    for (int64_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            registry->items[index] = registry->items[registry->count - 1];
            registry->count--;
            return 1;
        }
    }
    return 0;
}

int64_t reg_count(const Registry *registry) {
    return registry->count;
}

int reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->count = registry->count;
    snapshot->items = NULL;
    if (registry->count == 0) return 1;
    snapshot->items = (Task *)malloc((size_t)registry->count * sizeof(Task));
    if (snapshot->items == NULL) {
        snapshot->count = 0;
        return 0;
    }
    memcpy(snapshot->items, registry->items, (size_t)registry->count * sizeof(Task));
    return 1;
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    Task *copy = NULL;
    if (snapshot->count > 0) {
        copy = (Task *)malloc((size_t)snapshot->count * sizeof(Task));
        if (copy == NULL) return;
        memcpy(copy, snapshot->items, (size_t)snapshot->count * sizeof(Task));
    }
    free(registry->items);
    registry->items = copy;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
}
