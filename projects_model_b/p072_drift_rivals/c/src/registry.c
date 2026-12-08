#include "common.h"

static bool reg_reserve(Registry *registry, size_t needed) {
    Rival *grown;
    size_t capacity;
    if (needed <= registry->cap) {
        return true;
    }
    capacity = registry->cap == 0 ? 8 : registry->cap * 2;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Rival *)realloc(registry->items, capacity * sizeof(Rival));
    if (grown == NULL) {
        return false;
    }
    registry->items = grown;
    registry->cap = capacity;
    return true;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

StatusCode reg_add(Registry *registry, const Rival *rival) {
    if (reg_find_const(registry, rival->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (!reg_reserve(registry, registry->count + 1)) {
        return ST_BAD_ARG;
    }
    registry->items[registry->count++] = *rival;
    return ST_OK;
}

Rival *reg_find(Registry *registry, const char *id) {
    size_t i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

const Rival *reg_find_const(const Registry *registry, const char *id) {
    size_t i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    size_t i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, id) == 0) {
            if (i + 1 < registry->count) {
                memmove(&registry->items[i], &registry->items[i + 1],
                        (registry->count - i - 1) * sizeof(Rival));
            }
            registry->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_clone(const Registry *source, Registry *target) {
    reg_init(target);
    if (source->count == 0) {
        return ST_OK;
    }
    target->items = (Rival *)malloc(source->count * sizeof(Rival));
    if (target->items == NULL) {
        return ST_BAD_ARG;
    }
    memcpy(target->items, source->items, source->count * sizeof(Rival));
    target->count = source->count;
    target->cap = source->count;
    return ST_OK;
}

void reg_replace(Registry *registry, const Registry *source) {
    Registry copy;
    if (reg_clone(source, &copy) == ST_OK) {
        reg_free(registry);
        *registry = copy;
    }
}

size_t reg_size(const Registry *registry) {
    return registry->count;
}

int64_t reg_run_total(const Registry *registry) {
    int64_t total = 0;
    size_t i;
    for (i = 0; i < registry->count; ++i) {
        total += registry->items[i].runs;
    }
    return total;
}
