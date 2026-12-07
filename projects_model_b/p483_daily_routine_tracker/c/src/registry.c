#include "common.h"

Routine *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_contains(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

void reg_add(Registry *registry, const Routine *routine) {
    if (registry->count >= MAX_ROUTINES) {
        return;
    }
    registry->items[registry->count] = *routine;
    registry->count += 1;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) != 0) {
            continue;
        }
        for (int next = index; next < registry->count - 1; ++next) {
            registry->items[next] = registry->items[next + 1];
        }
        registry->count -= 1;
        return true;
    }
    return false;
}

int64_t reg_bump_version(Registry *registry) {
    registry->version += 1;
    return registry->version;
}

void reg_snapshot(const Registry *registry, Snapshot *out) {
    *out = *registry;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    *registry = *snapshot;
}
