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

static int reg_reserve(Registry *registry, size_t needed) {
    if (needed <= registry->capacity) {
        return 0;
    }
    size_t capacity = registry->capacity == 0 ? 8 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Archive *items = realloc(registry->items, capacity * sizeof(Archive));
    if (items == NULL) {
        return -1;
    }
    registry->items = items;
    registry->capacity = capacity;
    return 0;
}

StatusCode reg_add(Registry *registry, const Archive *archive) {
    for (size_t i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].ident, archive->ident) == 0) {
            registry->items[i] = *archive;
            return ST_OK;
        }
    }
    if (reg_reserve(registry, registry->count + 1) != 0) {
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *archive;
    registry->count += 1;
    return ST_OK;
}

Archive *reg_find(Registry *registry, const char *ident) {
    for (size_t i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].ident, ident) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

int reg_remove(Registry *registry, const char *ident) {
    for (size_t i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].ident, ident) == 0) {
            size_t tail = registry->count - i - 1;
            if (tail > 0) {
                memmove(&registry->items[i], &registry->items[i + 1],
                        tail * sizeof(Archive));
            }
            registry->count -= 1;
            return 1;
        }
    }
    return 0;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total_size(const Registry *registry) {
    int64_t total = 0;
    for (size_t i = 0; i < registry->count; i++) {
        total += registry->items[i].size;
    }
    return total;
}

int64_t reg_total_units(const Registry *registry) {
    int64_t total = 0;
    for (size_t i = 0; i < registry->count; i++) {
        total += dom_effective(&registry->items[i]);
    }
    return total;
}

void reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->count = registry->count;
    snapshot->items = NULL;
    if (registry->count == 0) {
        return;
    }
    snapshot->items = malloc(registry->count * sizeof(Archive));
    if (snapshot->items != NULL) {
        memcpy(snapshot->items, registry->items, registry->count * sizeof(Archive));
    } else {
        snapshot->count = 0;
    }
}

void reg_load(Registry *registry, const Snapshot *snapshot) {
    if (reg_reserve(registry, snapshot->count) != 0) {
        return;
    }
    if (snapshot->count > 0) {
        memcpy(registry->items, snapshot->items, snapshot->count * sizeof(Archive));
    }
    registry->count = snapshot->count;
}

void reg_snapshot_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}
