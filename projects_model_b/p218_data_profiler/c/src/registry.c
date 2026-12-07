#include "common.h"

static bool reserve_items(Registry *registry, int needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    int capacity = registry->capacity == 0 ? 4 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Dataset **items = (Dataset **)realloc(registry->items, (size_t)capacity * sizeof(Dataset *));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = capacity;
    return true;
}

static int compare_ids(const void *left, const void *right) {
    const Dataset *a = *(Dataset *const *)left;
    const Dataset *b = *(Dataset *const *)right;
    return strcmp(a->ident, b->ident);
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->size = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    for (int index = 0; index < registry->size; ++index) {
        dom_free(registry->items[index]);
    }
    free(registry->items);
    reg_init(registry);
}

bool reg_add(Registry *registry, Dataset *dataset) {
    if (reg_find(registry, dataset->ident) != NULL || !reserve_items(registry, registry->size + 1)) {
        return false;
    }
    registry->items[registry->size++] = dataset;
    return true;
}

Dataset *reg_find(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->size; ++index) {
        if (strcmp(registry->items[index]->ident, ident) == 0) {
            return registry->items[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->size; ++index) {
        if (strcmp(registry->items[index]->ident, ident) == 0) {
            dom_free(registry->items[index]);
            for (int cursor = index + 1; cursor < registry->size; ++cursor) {
                registry->items[cursor - 1] = registry->items[cursor];
            }
            registry->size -= 1;
            return true;
        }
    }
    return false;
}

Dataset **reg_sorted(Registry *registry, int *count) {
    *count = registry->size;
    if (registry->size == 0) {
        return NULL;
    }
    Dataset **items = (Dataset **)malloc((size_t)registry->size * sizeof(Dataset *));
    if (items == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(items, registry->items, (size_t)registry->size * sizeof(Dataset *));
    qsort(items, (size_t)registry->size, sizeof(Dataset *), compare_ids);
    return items;
}

void reg_snapshot_capture(Registry *registry, RegistrySnapshot *snapshot) {
    snapshot->size = registry->size;
    snapshot->items = NULL;
    if (registry->size == 0) {
        return;
    }
    snapshot->items = (Dataset **)malloc((size_t)registry->size * sizeof(Dataset *));
    if (snapshot->items == NULL) {
        snapshot->size = 0;
        return;
    }
    for (int index = 0; index < registry->size; ++index) {
        snapshot->items[index] = dom_clone(registry->items[index]);
    }
}

void reg_snapshot_free(RegistrySnapshot *snapshot) {
    for (int index = 0; index < snapshot->size; ++index) {
        dom_free(snapshot->items[index]);
    }
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->size = 0;
}

void reg_restore(Registry *registry, const RegistrySnapshot *snapshot) {
    reg_free(registry);
    if (!reserve_items(registry, snapshot->size)) {
        return;
    }
    for (int index = 0; index < snapshot->size; ++index) {
        Dataset *copy = dom_clone(snapshot->items[index]);
        if (copy != NULL) {
            registry->items[registry->size++] = copy;
        }
    }
}
