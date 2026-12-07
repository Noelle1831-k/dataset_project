#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    reg_init(registry);
}

StatusCode reg_add(Registry *registry, const Road *road) {
    if (reg_find(registry, road->id) != NULL) return ST_EXISTS;
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 16 : registry->capacity * 2;
        Road *items = realloc(registry->items, (size_t)next * sizeof(Road));
        if (items == NULL) return ST_EMPTY;
        registry->items = items;
        registry->capacity = next;
    }
    registry->items[registry->count] = *road;
    registry->count += 1;
    return ST_OK;
}

Road *reg_find(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            memmove(&registry->items[index], &registry->items[index + 1],
                    (size_t)(registry->count - index - 1) * sizeof(Road));
            registry->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

static int compare_roads(const void *left, const void *right) {
    const Road *a = *(Road *const *)left;
    const Road *b = *(Road *const *)right;
    return strcmp(a->id, b->id);
}

Road **reg_ordered(const Registry *registry, int *count) {
    Road **rows = malloc((size_t)(registry->count > 0 ? registry->count : 1) * sizeof(Road *));
    if (rows == NULL) {
        *count = 0;
        return NULL;
    }
    for (int index = 0; index < registry->count; ++index) rows[index] = (Road *)&registry->items[index];
    qsort(rows, (size_t)registry->count, sizeof(Road *), compare_roads);
    *count = registry->count;
    return rows;
}

Counts reg_counts(const Registry *registry) {
    Counts counts = {registry->count, 0, 0};
    for (int index = 0; index < registry->count; ++index) {
        if (registry->items[index].closed) counts.closed += 1;
    }
    counts.open = counts.total - counts.closed;
    return counts;
}

StatusCode reg_snapshot(const Registry *registry, Snapshot *out) {
    out->items = malloc((size_t)(registry->count > 0 ? registry->count : 1) * sizeof(Road));
    if (out->items == NULL) return ST_EMPTY;
    memcpy(out->items, registry->items, (size_t)registry->count * sizeof(Road));
    out->count = registry->count;
    return ST_OK;
}

void reg_snapshot_free(Snapshot *snapshot) {
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->count = 0;
}

StatusCode reg_restore(Registry *registry, const Snapshot *snapshot) {
    Road *items = malloc((size_t)(snapshot->count > 0 ? snapshot->count : 1) * sizeof(Road));
    if (items == NULL) return ST_EMPTY;
    memcpy(items, snapshot->items, (size_t)snapshot->count * sizeof(Road));
    free(registry->items);
    registry->items = items;
    registry->count = snapshot->count;
    registry->capacity = snapshot->count;
    return ST_OK;
}
