#include "common.h"

void reg_init(Registry *registry) {
    registry->capacity = 4;
    registry->count = 0;
    registry->items = (Reaction *)malloc(sizeof(Reaction) *
                                         (size_t)registry->capacity);
    if (registry->items == NULL) {
        registry->capacity = 0;
    }
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

int reg_find(const Registry *registry, const char *ident) {
    for (int index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].ident, ident) == 0) {
            return index;
        }
    }
    return -1;
}

bool reg_contains(const Registry *registry, const char *ident) {
    return reg_find(registry, ident) >= 0;
}

int reg_add(Registry *registry, const Reaction *reaction) {
    if (reg_contains(registry, reaction->ident)) {
        return -1;
    }
    if (registry->count == registry->capacity) {
        int next = registry->capacity == 0 ? 4 : registry->capacity * 2;
        Reaction *grown = (Reaction *)realloc(
            registry->items, sizeof(Reaction) * (size_t)next);
        if (grown == NULL) {
            return -1;
        }
        registry->items = grown;
        registry->capacity = next;
    }
    registry->items[registry->count] = *reaction;
    registry->count += 1;
    return registry->count - 1;
}

Reaction *reg_get(Registry *registry, const char *ident) {
    int index = reg_find(registry, ident);
    return index < 0 ? NULL : &registry->items[index];
}

bool reg_remove(Registry *registry, const char *ident) {
    int index = reg_find(registry, ident);
    if (index < 0) {
        return false;
    }
    for (int position = index + 1; position < registry->count; ++position) {
        registry->items[position - 1] = registry->items[position];
    }
    registry->count -= 1;
    return true;
}

int reg_clone(const Registry *registry, Reaction **out_items, int *out_count) {
    int count = registry->count;
    Reaction *copy = NULL;
    if (count > 0) {
        copy = (Reaction *)malloc(sizeof(Reaction) * (size_t)count);
        if (copy == NULL) {
            return -1;
        }
        memcpy(copy, registry->items, sizeof(Reaction) * (size_t)count);
    }
    *out_items = copy;
    *out_count = count;
    return 0;
}

void reg_replace(Registry *registry, Reaction *items, int count) {
    free(registry->items);
    registry->items = items;
    registry->count = count;
    registry->capacity = count;
}

i64 reg_total_runs(const Registry *registry) {
    i64 total = 0;
    for (int index = 0; index < registry->count; ++index) {
        total += registry->items[index].runs;
    }
    return total;
}
