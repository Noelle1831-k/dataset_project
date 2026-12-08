#include "common.h"

int reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    return 1;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    registry->rev = 0;
}

static bool ensure_capacity(Registry *registry) {
    if (registry->count >= registry->capacity) {
        int next = registry->capacity < 8 ? 8 : registry->capacity * 2;
        Racer *items = (Racer *)realloc(registry->items, (size_t)next * sizeof(Racer));
        if (items == NULL) {
            return false;
        }
        registry->items = items;
        registry->capacity = next;
    }
    return true;
}

bool reg_add(Registry *registry, const Racer *racer) {
    if (reg_find(registry, racer->id) != NULL) {
        return false;
    }
    if (!ensure_capacity(registry)) {
        return false;
    }
    registry->items[registry->count] = *racer;
    registry->count += 1;
    return true;
}

Racer *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            for (int move = index + 1; move < registry->count; ++move) {
                registry->items[move - 1] = registry->items[move];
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

int64_t reg_total_runs(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += registry->items[index].runs;
    }
    return total;
}

int64_t reg_total_points(const Registry *registry) {
    int64_t total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += registry->items[index].points;
    }
    return total;
}

int64_t reg_bump_revision(Registry *registry) {
    registry->rev += 1;
    return registry->rev;
}

bool reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->rev = registry->rev;
    snapshot->count = registry->count;
    snapshot->items = NULL;
    if (registry->count == 0) {
        return true;
    }
    snapshot->items = (Racer *)malloc((size_t)registry->count * sizeof(Racer));
    if (snapshot->items == NULL) {
        snapshot->count = 0;
        return false;
    }
    memcpy(snapshot->items, registry->items, (size_t)registry->count * sizeof(Racer));
    return true;
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
    snapshot->rev = 0;
}

bool reg_restore(Registry *registry, const Snapshot *snapshot) {
    Racer *items = NULL;
    if (snapshot->count > 0) {
        items = (Racer *)malloc((size_t)snapshot->count * sizeof(Racer));
        if (items == NULL) {
            return false;
        }
        memcpy(items, snapshot->items, (size_t)snapshot->count * sizeof(Racer));
    }
    free(registry->items);
    registry->items = items;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    registry->rev = snapshot->rev;
    return true;
}
