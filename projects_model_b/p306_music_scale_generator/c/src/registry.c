#include "common.h"

static int entity_compare(const void *left, const void *right) {
    const ScaleEntity *a = (const ScaleEntity *)left;
    const ScaleEntity *b = (const ScaleEntity *)right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int reg_find(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

const ScaleEntity *reg_get(const Registry *registry, const char *id) {
    int index = reg_find(registry, id);
    return index >= 0 ? &registry->items[index] : NULL;
}

void reg_rebuild_index(Registry *registry) {
    registry->scale_slots = 0;
    memset(registry->scale_counts, 0, sizeof(registry->scale_counts));
    for (int item = 0; item < registry->count; item++) {
        const char *scale = registry->items[item].scale;
        int slot = -1;
        for (int candidate = 0; candidate < registry->scale_slots; candidate++) {
            if (strcmp(registry->scale_names[candidate], scale) == 0) {
                slot = candidate;
                break;
            }
        }
        if (slot < 0 && registry->scale_slots < MAX_SCALE_SLOTS) {
            slot = registry->scale_slots++;
            snprintf(registry->scale_names[slot], sizeof(registry->scale_names[slot]), "%s", scale);
            registry->scale_counts[slot] = 0;
        }
        if (slot >= 0) {
            registry->scale_ids[slot][registry->scale_counts[slot]] = item;
            registry->scale_counts[slot]++;
        }
    }
}

StatusCode reg_add(Registry *registry, const ScaleEntity *entity) {
    if (!dom_valid(entity)) {
        return ST_BAD_ARG;
    }
    if (reg_find(registry, entity->id) >= 0) {
        return ST_DUPLICATE;
    }
    if (registry->count >= MAX_ENTITIES) {
        return ST_FULL;
    }
    registry->items[registry->count] = *entity;
    registry->count++;
    reg_rebuild_index(registry);
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const ScaleEntity *entity) {
    int index = reg_find(registry, entity->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    if (!dom_valid(entity)) {
        return ST_BAD_ARG;
    }
    registry->items[index] = *entity;
    reg_rebuild_index(registry);
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id, ScaleEntity *removed) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *removed = registry->items[index];
    for (int cursor = index; cursor + 1 < registry->count; cursor++) {
        registry->items[cursor] = registry->items[cursor + 1];
    }
    registry->count--;
    reg_rebuild_index(registry);
    return ST_OK;
}

StatusCode reg_require(const Registry *registry, const char *id, ScaleEntity *entity) {
    int index = reg_find(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    *entity = registry->items[index];
    return ST_OK;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

void reg_all(const Registry *registry, ScaleEntity *output, int *count) {
    memcpy(output, registry->items, (size_t)registry->count * sizeof(ScaleEntity));
    qsort(output, (size_t)registry->count, sizeof(ScaleEntity), entity_compare);
    *count = registry->count;
}

void reg_by_scale(const Registry *registry, const char *scale, ScaleEntity *output, int *count) {
    if (scale == NULL) {
        reg_all(registry, output, count);
        return;
    }
    int found = -1;
    for (int slot = 0; slot < registry->scale_slots; slot++) {
        if (strcmp(registry->scale_names[slot], scale) == 0) {
            found = slot;
            break;
        }
    }
    if (found < 0 || found >= MAX_SCALE_SLOTS) {
        *count = 0;
        return;
    }
    int used = 0;
    for (int cursor = 0; cursor < registry->scale_counts[found]; cursor++) {
        int index = registry->scale_ids[found][cursor];
        if (index >= 0 && index < registry->count) {
            output[used++] = registry->items[index];
        }
    }
    qsort(output, (size_t)used, sizeof(ScaleEntity), entity_compare);
    *count = used;
}

StatusCode reg_snapshot(const Registry *registry, Snapshot *snapshot) {
    snapshot->count = registry->count;
    snapshot->items = NULL;
    if (registry->count == 0) {
        return ST_OK;
    }
    snapshot->items = (ScaleEntity *)malloc((size_t)registry->count * sizeof(ScaleEntity));
    if (snapshot->items == NULL) {
        snapshot->count = 0;
        return ST_INTERNAL;
    }
    memcpy(snapshot->items, registry->items, (size_t)registry->count * sizeof(ScaleEntity));
    return ST_OK;
}

void reg_restore(Registry *registry, const Snapshot *snapshot) {
    int count = snapshot->count;
    if (count < 0 || count > MAX_ENTITIES) {
        count = 0;
    }
    if (count > 0 && snapshot->items != NULL) {
        memcpy(registry->items, snapshot->items, (size_t)count * sizeof(ScaleEntity));
    }
    registry->count = count;
    reg_rebuild_index(registry);
}

void reg_free_snapshot(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}
