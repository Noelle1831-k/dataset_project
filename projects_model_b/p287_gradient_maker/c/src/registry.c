#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

Gradient *reg_get(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

const Gradient *reg_get_const(const Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Gradient *gradient) {
    if (reg_get(registry, gradient->id) != NULL) {
        return false;
    }
    if (registry->count >= GM_MAX_ENTITIES) {
        return false;
    }
    registry->items[registry->count] = *gradient;
    registry->count += 1;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].id, id) == 0) {
            for (int j = i; j + 1 < registry->count; j++) {
                registry->items[j] = registry->items[j + 1];
            }
            registry->count -= 1;
            return true;
        }
    }
    return false;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

i64 reg_stop_total(const Registry *registry) {
    i64 total = 0;
    for (int i = 0; i < registry->count; i++) {
        total += registry->items[i].stop_count;
    }
    return total;
}

static int compare_ids(const void *left, const void *right) {
    const Gradient *a = *(const Gradient *const *)left;
    const Gradient *b = *(const Gradient *const *)right;
    return strcmp(a->id, b->id);
}

int reg_all(const Registry *registry, const Gradient **rows, int max_rows) {
    int count = registry->count < max_rows ? registry->count : max_rows;
    for (int i = 0; i < count; i++) {
        rows[i] = &registry->items[i];
    }
    qsort(rows, (size_t)count, sizeof(const Gradient *), compare_ids);
    return count;
}
