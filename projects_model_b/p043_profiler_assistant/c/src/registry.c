#include "common.h"

static ptrdiff_t reg_index(const Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->len; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return (ptrdiff_t)index;
        }
    }
    return -1;
}

static bool reg_reserve(Registry *registry, size_t needed) {
    if (needed <= registry->cap) {
        return true;
    }
    size_t capacity = registry->cap == 0 ? 8 : registry->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    Profile *items = realloc(registry->items, capacity * sizeof(Profile));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->cap = capacity;
    return true;
}

int reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
    return reg_reserve(registry, 8) ? 0 : -1;
}

void reg_free(Registry *registry) {
    free(registry->items);
    memset(registry, 0, sizeof(*registry));
}

bool reg_register(Registry *registry, const Profile *profile) {
    if (reg_index(registry, profile->id) >= 0) {
        return false;
    }
    if (!reg_reserve(registry, registry->len + 1)) {
        return false;
    }
    registry->items[registry->len] = *profile;
    registry->len += 1;
    return true;
}

bool reg_force_insert(Registry *registry, const Profile *profile) {
    ptrdiff_t found = reg_index(registry, profile->id);
    if (found >= 0) {
        registry->items[found] = *profile;
        return true;
    }
    if (!reg_reserve(registry, registry->len + 1)) {
        return false;
    }
    registry->items[registry->len] = *profile;
    registry->len += 1;
    return true;
}

void reg_force_remove(Registry *registry, const char *id) {
    ptrdiff_t found = reg_index(registry, id);
    if (found < 0) {
        return;
    }
    for (size_t index = (size_t)found; index + 1 < registry->len; ++index) {
        registry->items[index] = registry->items[index + 1];
    }
    registry->len -= 1;
}

Profile *reg_get(Registry *registry, const char *id) {
    ptrdiff_t found = reg_index(registry, id);
    return found < 0 ? NULL : &registry->items[found];
}

bool reg_remove(Registry *registry, const char *id, Profile *removed) {
    ptrdiff_t found = reg_index(registry, id);
    if (found < 0) {
        return false;
    }
    *removed = registry->items[found];
    for (size_t index = (size_t)found; index + 1 < registry->len; ++index) {
        registry->items[index] = registry->items[index + 1];
    }
    registry->len -= 1;
    return true;
}

bool reg_replace(Registry *registry, const Profile *profile) {
    ptrdiff_t found = reg_index(registry, profile->id);
    if (found < 0) {
        return false;
    }
    registry->items[found] = *profile;
    return true;
}

size_t reg_count(const Registry *registry) {
    return registry->len;
}

static int reg_compare_id(const void *left, const void *right) {
    const Profile *a = left;
    const Profile *b = right;
    return strcmp(a->id, b->id);
}

Profile *reg_sorted(const Registry *registry, size_t *count) {
    *count = registry->len;
    if (registry->len == 0) {
        return NULL;
    }
    Profile *copy = malloc(registry->len * sizeof(Profile));
    if (copy == NULL) {
        *count = 0;
        return NULL;
    }
    memcpy(copy, registry->items, registry->len * sizeof(Profile));
    qsort(copy, registry->len, sizeof(Profile), reg_compare_id);
    return copy;
}
