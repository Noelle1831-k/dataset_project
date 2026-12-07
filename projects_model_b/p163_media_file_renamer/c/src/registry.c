#include "common.h"

static int compare_ids(const void *left, const void *right) {
    const MediaFile *a = left;
    const MediaFile *b = right;
    return strcmp(a->id, b->id);
}

void reg_init(Registry *registry) {
    registry->count = 0;
}

bool reg_add(Registry *registry, const MediaFile *record) {
    if (registry->count >= MAX_RECORDS) {
        return false;
    }
    if (reg_get(registry, record->id) != NULL ||
        reg_name_used(registry, record->name, "")) {
        return false;
    }
    registry->items[registry->count] = dom_clone(record);
    registry->count++;
    return true;
}

MediaFile *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_remove(Registry *registry, const char *id, MediaFile *out) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            *out = dom_clone(&registry->items[index]);
            for (int move = index + 1; move < registry->count; move++) {
                registry->items[move - 1] = registry->items[move];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

void reg_restore(Registry *registry, const MediaFile *record) {
    MediaFile *current = reg_get(registry, record->id);
    if (current != NULL) {
        *current = dom_clone(record);
    } else if (registry->count < MAX_RECORDS) {
        registry->items[registry->count] = dom_clone(record);
        registry->count++;
    }
}

void reg_erase(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            for (int move = index + 1; move < registry->count; move++) {
                registry->items[move - 1] = registry->items[move];
            }
            registry->count--;
            return;
        }
    }
}

int reg_count(const Registry *registry) {
    return registry->count;
}

bool reg_name_used(const Registry *registry, const char *name, const char *exclude) {
    for (int index = 0; index < registry->count; index++) {
        if (exclude != NULL && exclude[0] != '\0' &&
            strcmp(registry->items[index].id, exclude) == 0) {
            continue;
        }
        if (strcmp(registry->items[index].name, name) == 0) {
            return true;
        }
    }
    return false;
}

int reg_copy_all(const Registry *registry, MediaFile *out) {
    for (int index = 0; index < registry->count; index++) {
        out[index] = dom_clone(&registry->items[index]);
    }
    return registry->count;
}

int reg_records_sorted(const Registry *registry, MediaFile *out) {
    int count = reg_copy_all(registry, out);
    qsort(out, (size_t)count, sizeof(MediaFile), compare_ids);
    return count;
}
