#include "common.h"

static StatusCode reg_reserve(Registry *registry, size_t needed) {
    if (needed <= registry->capacity) {
        return ST_OK;
    }
    size_t capacity = registry->capacity == 0 ? 8 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Activity *items = (Activity *)realloc(registry->items, capacity * sizeof(Activity));
    if (items == NULL) {
        return ST_LIMIT;
    }
    registry->items = items;
    registry->capacity = capacity;
    return ST_OK;
}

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

static size_t reg_index(const Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return index;
        }
    }
    return registry->count;
}

const Activity *reg_find(const Registry *registry, const char *ident) {
    size_t index = reg_index(registry, ident);
    return index < registry->count ? &registry->items[index] : NULL;
}

StatusCode reg_insert(Registry *registry, const Activity *activity) {
    if (registry->count >= TT_MAX_ACTIVE) {
        return ST_LIMIT;
    }
    StatusCode status = reg_reserve(registry, registry->count + 1);
    if (status != ST_OK) {
        return status;
    }
    registry->items[registry->count] = *activity;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const char *ident, int64_t minutes,
                       Activity *updated) {
    size_t index = reg_index(registry, ident);
    if (index >= registry->count) {
        return ST_NOT_FOUND;
    }
    registry->items[index].minutes = minutes;
    *updated = registry->items[index];
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *ident, Activity *removed) {
    size_t index = reg_index(registry, ident);
    if (index >= registry->count) {
        return ST_NOT_FOUND;
    }
    *removed = registry->items[index];
    if (index + 1 < registry->count) {
        memmove(&registry->items[index], &registry->items[index + 1],
                (registry->count - index - 1) * sizeof(Activity));
    }
    registry->count -= 1;
    return ST_OK;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_total(const Registry *registry) {
    int64_t total = 0;
    for (size_t index = 0; index < registry->count; ++index) {
        total += registry->items[index].minutes;
    }
    return total;
}

StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->items = NULL;
    snapshot->count = 0;
    if (registry->count == 0) {
        return ST_OK;
    }
    Activity *items = (Activity *)malloc(registry->count * sizeof(Activity));
    if (items == NULL) {
        return ST_LIMIT;
    }
    memcpy(items, registry->items, registry->count * sizeof(Activity));
    snapshot->items = items;
    snapshot->count = registry->count;
    return ST_OK;
}

void snap_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

StatusCode reg_restore(Registry *registry, const Snapshot *snapshot) {
    StatusCode status = reg_reserve(registry, snapshot->count);
    if (status != ST_OK) {
        return status;
    }
    if (snapshot->count > 0) {
        memcpy(registry->items, snapshot->items, snapshot->count * sizeof(Activity));
    }
    registry->count = snapshot->count;
    return ST_OK;
}
