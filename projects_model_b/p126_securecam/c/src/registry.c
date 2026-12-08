#include "common.h"

static bool reg_reserve(Registry *registry, size_t needed) {
    Camera *grown = NULL;
    size_t capacity = 0;
    if (needed <= registry->capacity) {
        return true;
    }
    capacity = registry->capacity == 0 ? 4 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Camera *)realloc(registry->items, capacity * sizeof(Camera));
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->capacity = capacity;
    return true;
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->items);
    memset(registry, 0, sizeof(*registry));
}

Camera *reg_find(Registry *registry, const char *id) {
    size_t index = 0;
    for (; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Camera *reg_find_const(const Registry *registry, const char *id) {
    size_t index = 0;
    for (; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Camera *camera) {
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    registry->items[registry->count] = *camera;
    registry->count += 1;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    size_t index = 0;
    for (; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            size_t move = index + 1;
            for (; move < registry->count; move += 1) {
                registry->items[move - 1] = registry->items[move];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

size_t reg_size(const Registry *registry) {
    return registry->count;
}

bool reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    memset(snapshot, 0, sizeof(*snapshot));
    if (registry->count > 0) {
        snapshot->items =
            (Camera *)malloc(registry->count * sizeof(Camera));
        if (snapshot->items == NULL) {
            return false;
        }
        memcpy(snapshot->items, registry->items,
               registry->count * sizeof(Camera));
    }
    snapshot->count = registry->count;
    snapshot->total_events = registry->total_events;
    snapshot->total_alerts = registry->total_alerts;
    return true;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    Camera *restored = NULL;
    if (snapshot->count > 0) {
        restored = (Camera *)malloc(snapshot->count * sizeof(Camera));
        if (restored == NULL) {
            return;
        }
        memcpy(restored, snapshot->items,
               snapshot->count * sizeof(Camera));
    }
    free(registry->items);
    registry->items = restored;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    registry->total_events = snapshot->total_events;
    registry->total_alerts = snapshot->total_alerts;
}

StateCounts reg_state_counts(const Registry *registry) {
    StateCounts counts = {0, 0, 0};
    size_t index = 0;
    for (; index < registry->count; index += 1) {
        if (registry->items[index].status == CAM_ONLINE) {
            counts.online += 1;
        } else if (registry->items[index].status == CAM_OFFLINE) {
            counts.offline += 1;
        } else {
            counts.tampered += 1;
        }
    }
    return counts;
}
