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

int reg_count(const Registry *registry) {
    return registry->count;
}

const CultureItem *reg_at(const Registry *registry, int index) {
    if (index < 0 || index >= registry->count) {
        return NULL;
    }
    return &registry->items[index];
}

static int reg_position(const Registry *registry, const char *ident) {
    int low = 0;
    int high = registry->count - 1;
    while (low <= high) {
        int middle = low + (high - low) / 2;
        int order = strcmp(registry->items[middle].ident, ident);
        if (order == 0) {
            return middle;
        }
        if (order < 0) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return low;
}

const CultureItem *reg_find(const Registry *registry, const char *ident) {
    int position = reg_position(registry, ident);
    if (position < registry->count && strcmp(registry->items[position].ident, ident) == 0) {
        return &registry->items[position];
    }
    return NULL;
}

static bool reg_reserve(Registry *registry, int needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    if (needed > MAX_ITEMS) {
        return false;
    }
    int capacity = registry->capacity == 0 ? 4 : registry->capacity;
    while (capacity < needed && capacity < MAX_ITEMS) {
        capacity = capacity <= MAX_ITEMS / 2 ? capacity * 2 : MAX_ITEMS;
    }
    CultureItem *items = realloc(registry->items, (size_t)capacity * sizeof(CultureItem));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = capacity;
    return true;
}

bool reg_add(Registry *registry, const CultureItem *item) {
    if (reg_find(registry, item->ident) != NULL || registry->count >= MAX_ITEMS) {
        return false;
    }
    if (!reg_reserve(registry, registry->count + 1)) {
        return false;
    }
    int position = reg_position(registry, item->ident);
    for (int index = registry->count; index > position; index--) {
        registry->items[index] = registry->items[index - 1];
    }
    registry->items[position] = *item;
    registry->count++;
    return true;
}

bool reg_replace(Registry *registry, const CultureItem *item) {
    int position = reg_position(registry, item->ident);
    if (position >= registry->count ||
        strcmp(registry->items[position].ident, item->ident) != 0) {
        return false;
    }
    registry->items[position] = *item;
    return true;
}

bool reg_remove(Registry *registry, const char *ident) {
    int position = reg_position(registry, ident);
    if (position >= registry->count ||
        strcmp(registry->items[position].ident, ident) != 0) {
        return false;
    }
    for (int index = position; index + 1 < registry->count; index++) {
        registry->items[index] = registry->items[index + 1];
    }
    registry->count--;
    return true;
}

bool reg_copy(Registry *target, const Registry *source) {
    reg_init(target);
    if (source->count == 0) {
        return true;
    }
    target->items = malloc((size_t)source->count * sizeof(CultureItem));
    if (target->items == NULL) {
        return false;
    }
    memcpy(target->items, source->items, (size_t)source->count * sizeof(CultureItem));
    target->count = source->count;
    target->capacity = source->count;
    return true;
}

void reg_restore(Registry *target, const Registry *source) {
    if (target == source) {
        return;
    }
    Registry replacement;
    if (!reg_copy(&replacement, source)) {
        return;
    }
    reg_free(target);
    *target = replacement;
}
