#include "common.h"

static int reg_find_index(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

static bool reg_reserve(Registry *registry, int needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    int capacity = registry->capacity == 0 ? 8 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Track *items = realloc(registry->items, (size_t)capacity * sizeof(Track));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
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

bool reg_add(Registry *registry, const Track *track) {
    if (reg_find_index(registry, track->id) >= 0) {
        return false;
    }
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    registry->items[registry->count] = *track;
    registry->count += 1;
    registry->created += 1;
    return true;
}

bool reg_put(Registry *registry, const Track *track) {
    int index = reg_find_index(registry, track->id);
    if (index < 0) {
        return false;
    }
    registry->items[index] = *track;
    return true;
}

bool reg_exists(const Registry *registry, const char *id) {
    return reg_find_index(registry, id) >= 0;
}

const Track *reg_get(const Registry *registry, const char *id) {
    int index = reg_find_index(registry, id);
    if (index < 0) {
        return NULL;
    }
    return &registry->items[index];
}

bool reg_remove(Registry *registry, const char *id) {
    int index = reg_find_index(registry, id);
    if (index < 0) {
        return false;
    }
    registry->items[index] = registry->items[registry->count - 1];
    registry->count -= 1;
    registry->removed += 1;
    return true;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

const Track *reg_at(const Registry *registry, int index) {
    if (index < 0 || index >= registry->count) {
        return NULL;
    }
    return &registry->items[index];
}

static int track_id_order(const void *left, const void *right) {
    const Track *a = (const Track *)left;
    const Track *b = (const Track *)right;
    return strcmp(a->id, b->id);
}

int reg_copy_sorted(const Registry *registry, Track *out) {
    if (registry->count > 0) {
        memcpy(out, registry->items, (size_t)registry->count * sizeof(Track));
        qsort(out, (size_t)registry->count, sizeof(Track), track_id_order);
    }
    return registry->count;
}

bool reg_snapshot(const Registry *registry, Snapshot *out) {
    memset(out, 0, sizeof(*out));
    if (registry->count > 0) {
        out->items = malloc((size_t)registry->count * sizeof(Track));
        if (out->items == NULL) {
            return false;
        }
        memcpy(out->items, registry->items, (size_t)registry->count * sizeof(Track));
    }
    out->count = registry->count;
    out->created = registry->created;
    out->removed = registry->removed;
    return true;
}

void reg_restore_take(Registry *registry, Snapshot *snapshot) {
    free(registry->items);
    registry->items = snapshot->items;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    registry->created = snapshot->created;
    registry->removed = snapshot->removed;
    snapshot->items = NULL;
    snapshot->count = 0;
}
