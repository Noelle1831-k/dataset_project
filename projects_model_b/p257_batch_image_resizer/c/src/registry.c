#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

ImageRecord *reg_find(Registry *registry, const char *ident) {
    for (size_t i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, ident) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

int reg_add(Registry *registry, const ImageRecord *record) {
    if (registry->count >= MAX_RECORDS || reg_find(registry, record->id) != NULL) {
        return 0;
    }
    registry->items[registry->count] = *record;
    registry->count++;
    return 1;
}

int reg_remove(Registry *registry, const char *ident) {
    for (size_t i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, ident) == 0) {
            for (size_t j = i + 1; j < registry->count; j++) {
                registry->items[j - 1] = registry->items[j];
            }
            registry->count--;
            return 1;
        }
    }
    return 0;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

int64_t reg_resized_count(const Registry *registry) {
    int64_t total = 0;
    for (size_t i = 0; i < registry->count; i++) {
        if (registry->items[i].resized) {
            total++;
        }
    }
    return total;
}

int reg_snapshot(const Registry *registry, ImageRecord **items, size_t *count) {
    *count = registry->count;
    *items = NULL;
    if (registry->count == 0) {
        return 1;
    }
    ImageRecord *copy = (ImageRecord *)malloc(registry->count * sizeof(ImageRecord));
    if (copy == NULL) {
        return 0;
    }
    memcpy(copy, registry->items, registry->count * sizeof(ImageRecord));
    *items = copy;
    return 1;
}

void reg_restore(Registry *registry, const ImageRecord *items, size_t count) {
    registry->count = 0;
    if (count > 0 && items != NULL) {
        if (count > MAX_RECORDS) {
            count = MAX_RECORDS;
        }
        memcpy(registry->items, items, count * sizeof(ImageRecord));
        registry->count = count;
    }
}
