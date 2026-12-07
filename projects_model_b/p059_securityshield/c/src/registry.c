#include "common.h"

static bool reg_reserve(Registry *registry, int wanted) {
    if (wanted <= registry->capacity) {
        return true;
    }
    int capacity = registry->capacity == 0 ? 8 : registry->capacity;
    while (capacity < wanted) {
        capacity *= 2;
    }
    Device *items = realloc(registry->items, (size_t)capacity * sizeof(Device));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = capacity;
    return true;
}

bool reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
    return true;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

int reg_size(const Registry *registry) { return registry->count; }

Device *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Device *device) {
    if (reg_find(registry, device->id) != NULL) {
        return false;
    }
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    registry->items[registry->count] = *device;
    registry->count++;
    return true;
}

bool reg_replace(Registry *registry, const Device *device) {
    Device *existing = reg_find(registry, device->id);
    if (existing == NULL) {
        return false;
    }
    *existing = *device;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            for (int move = index + 1; move < registry->count; move++) {
                registry->items[move - 1] = registry->items[move];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

bool reg_restore(Registry *registry, const Device *device) {
    Device *existing = reg_find(registry, device->id);
    if (existing != NULL) {
        *existing = *device;
        return true;
    }
    return reg_add(registry, device);
}

StatusCounts reg_status_counts(const Registry *registry) {
    StatusCounts counts = {0, 0, 0};
    for (int index = 0; index < registry->count; index++) {
        const char *status = registry->items[index].status;
        if (strcmp(status, "active") == 0) counts.active++;
        else if (strcmp(status, "quarantined") == 0) counts.quarantined++;
        else if (strcmp(status, "offline") == 0) counts.offline++;
    }
    return counts;
}
