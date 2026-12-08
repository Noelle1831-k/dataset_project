#include "common.h"

#define REG_MIN_CAPACITY 8

static bool reg_reserve(Registry *registry, int needed) {
    if (needed <= registry->capacity) {
        return true;
    }
    int capacity = registry->capacity < REG_MIN_CAPACITY
                       ? REG_MIN_CAPACITY
                       : registry->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Clip *items = (Clip *)realloc(
        registry->items, (size_t)capacity * sizeof(Clip)
    );
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = capacity;
    return true;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->size = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    reg_init(registry);
}

int reg_size(const Registry *registry) {
    return registry->size;
}

bool reg_has(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->size; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

Clip *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->size; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

const Clip *reg_get_const(const Registry *registry, const char *id) {
    for (int index = 0; index < registry->size; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

bool reg_put(Registry *registry, const Clip *clip) {
    Clip *existing = reg_get(registry, clip->id);
    if (existing != NULL) {
        *existing = *clip;
        return true;
    }
    if (!reg_reserve(registry, registry->size + 1)) {
        return false;
    }
    registry->items[registry->size] = *clip;
    registry->size += 1;
    return true;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->size; ++index) {
        if (strcmp(registry->items[index].id, id) == 0) {
            const int shifted = registry->size - index - 1;
            if (shifted > 0) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (size_t)shifted * sizeof(Clip));
            }
            registry->size -= 1;
            return true;
        }
    }
    return false;
}

bool reg_clone(Registry *destination, const Registry *source) {
    reg_init(destination);
    if (source->size == 0) {
        return true;
    }
    if (!reg_reserve(destination, source->size)) {
        return false;
    }
    memcpy(destination->items, source->items,
           (size_t)source->size * sizeof(Clip));
    destination->size = source->size;
    return true;
}

bool reg_restore(Registry *registry, const Registry *snapshot) {
    if (snapshot->size == 0) {
        registry->size = 0;
        return true;
    }
    if (!reg_reserve(registry, snapshot->size)) {
        return false;
    }
    memcpy(registry->items, snapshot->items,
           (size_t)snapshot->size * sizeof(Clip));
    registry->size = snapshot->size;
    return true;
}
