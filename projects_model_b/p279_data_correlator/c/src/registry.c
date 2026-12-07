#include "common.h"

void reg_init(Registry *registry) {
    registry->revision = 0;
    registry->count = 0;
}

bool reg_contains(const Registry *registry, const char *ident) {
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

Series *reg_find(Registry *registry, const char *ident) {
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Series *reg_find_const(const Registry *registry, const char *ident) {
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Series *series, Error *error) {
    if (registry->count >= DC_MAX_SERIES) {
        err_set(error, "LIMIT");
        return false;
    }
    registry->items[registry->count] = *series;
    registry->count += 1;
    registry->revision += 1;
    return true;
}

bool reg_remove(Registry *registry, const char *ident, Error *error) {
    int index;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            if (index + 1 < registry->count) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (size_t)(registry->count - index - 1) * sizeof(Series));
            }
            registry->count -= 1;
            registry->revision += 1;
            return true;
        }
    }
    err_set(error, "NOT_FOUND");
    return false;
}

void reg_commit(Registry *registry) {
    registry->revision += 1;
}

int64_t reg_revision(const Registry *registry) {
    return registry->revision;
}

void reg_snapshot(const Registry *registry, RegSnapshot *snapshot) {
    snapshot->revision = registry->revision;
    snapshot->count = registry->count;
    if (registry->count > 0) {
        memcpy(snapshot->items, registry->items,
               (size_t)registry->count * sizeof(Series));
    }
}

void reg_restore(Registry *registry, const RegSnapshot *snapshot) {
    registry->revision = snapshot->revision;
    registry->count = snapshot->count;
    if (snapshot->count > 0) {
        memcpy(registry->items, snapshot->items,
               (size_t)snapshot->count * sizeof(Series));
    }
}
