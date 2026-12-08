#include "common.h"

static int compare_colors(const void *left, const void *right) {
    const Color *a = (const Color *)left;
    const Color *b = (const Color *)right;
    return strcmp(a->ident, b->ident);
}

bool reg_init(Registry *registry) {
    registry->items = (Color *)malloc(sizeof(Color) * 4);
    registry->count = 0;
    registry->capacity = 4;
    return registry->items != NULL;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

bool reg_has(const Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return true;
        }
    }
    return false;
}

Color *reg_get(Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

static bool ensure_capacity(Registry *registry, size_t needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    size_t capacity = registry->capacity == 0 ? 4 : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Color *grown = (Color *)realloc(registry->items, sizeof(Color) * capacity);
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->capacity = capacity;
    return true;
}

bool reg_add(Registry *registry, const Color *color) {
    if (reg_has(registry, color->ident)) {
        return false;
    }
    if (!ensure_capacity(registry, registry->count + 1)) {
        return false;
    }
    registry->items[registry->count] = *color;
    ++registry->count;
    return true;
}

bool reg_replace(Registry *registry, const Color *color) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, color->ident) == 0) {
            registry->items[index] = *color;
            return true;
        }
    }
    return false;
}

bool reg_remove(Registry *registry, const char *ident) {
    for (size_t index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            for (size_t move = index + 1; move < registry->count; ++move) {
                registry->items[move - 1] = registry->items[move];
            }
            --registry->count;
            return true;
        }
    }
    return false;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

Color *reg_values(const Registry *registry, size_t *count) {
    *count = registry->count;
    if (registry->count == 0) {
        return NULL;
    }
    Color *values = (Color *)malloc(sizeof(Color) * registry->count);
    if (values == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(values, registry->items, sizeof(Color) * registry->count);
    qsort(values, registry->count, sizeof(Color), compare_colors);
    return values;
}

Color *reg_snapshot(const Registry *registry, size_t *count) {
    return reg_values(registry, count);
}

bool reg_restore(Registry *registry, const Color *snapshot, size_t count) {
    if (!ensure_capacity(registry, count)) {
        return false;
    }
    if (count > 0 && snapshot != NULL) {
        memcpy(registry->items, snapshot, sizeof(Color) * count);
    }
    registry->count = count;
    return true;
}

void reg_role_counts(const Registry *registry, int counts[5]) {
    for (int role = 0; role < 5; ++role) {
        counts[role] = 0;
    }
    for (size_t index = 0; index < registry->count; ++index) {
        for (int role = 0; role < 5; ++role) {
            if (strcmp(registry->items[index].role, dom_role_name(role)) == 0) {
                counts[role] += 1;
                break;
            }
        }
    }
}
