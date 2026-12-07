#include "common.h"

Entry *reg_get(Registry *registry, const char *path) {
    if (registry == NULL || path == NULL) {
        return NULL;
    }
    for (int i = 0; i < registry->count; i += 1) {
        if (strcmp(registry->items[i].path, path) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

int reg_put(Registry *registry, const Entry *entry) {
    Entry *existing = reg_get(registry, entry->path);
    if (existing != NULL) {
        *existing = *entry;
        return 1;
    }
    if (registry->count >= MAX_ENTRIES) {
        return 0;
    }
    registry->items[registry->count] = *entry;
    registry->count += 1;
    return 1;
}

int reg_remove(Registry *registry, const char *path) {
    for (int i = 0; i < registry->count; i += 1) {
        if (strcmp(registry->items[i].path, path) == 0) {
            for (int j = i; j + 1 < registry->count; j += 1) {
                registry->items[j] = registry->items[j + 1];
            }
            registry->count -= 1;
            return 1;
        }
    }
    return 0;
}

int64_t reg_total(const Registry *registry) {
    int64_t total = 0;
    for (int i = 0; i < registry->count; i += 1) {
        total += registry->items[i].size;
    }
    return total;
}
