#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

Dataset *reg_find(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

StatusCode reg_put(Registry *registry, const Dataset *dataset) {
    Dataset *existing = reg_find(registry, dataset->id);
    if (existing != NULL) {
        dom_clone(existing, dataset);
        return ST_OK;
    }
    if (registry->count >= MAX_DATASETS) return ST_FULL;
    dom_clone(&registry->items[registry->count], dataset);
    registry->count++;
    return ST_OK;
}

bool reg_remove(Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, ident) == 0) {
            for (int move = index; move + 1 < registry->count; move++) {
                dom_clone(&registry->items[move], &registry->items[move + 1]);
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

bool reg_contains(const Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, ident) == 0) return true;
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

static int compare_dataset_id(const void *left, const void *right) {
    const Dataset *a = (const Dataset *)left;
    const Dataset *b = (const Dataset *)right;
    return strcmp(a->id, b->id);
}

int reg_collect(Registry *registry, Dataset *out, int capacity) {
    int count = registry->count < capacity ? registry->count : capacity;
    for (int index = 0; index < count; index++) {
        dom_clone(&out[index], &registry->items[index]);
    }
    qsort(out, (size_t)count, sizeof(Dataset), compare_dataset_id);
    return count;
}
