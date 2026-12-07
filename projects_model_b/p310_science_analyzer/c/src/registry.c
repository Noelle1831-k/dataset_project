#include "common.h"

static bool reg_reserve(Registry *registry, size_t needed) {
    Sample *grown = NULL;
    size_t capacity = 0;
    if (needed <= registry->capacity) return true;
    capacity = registry->capacity == 0 ? 16 : registry->capacity * 2;
    while (capacity < needed) capacity *= 2;
    grown = (Sample *)realloc(registry->items, capacity * sizeof(Sample));
    if (grown == NULL) return false;
    registry->items = grown;
    registry->capacity = capacity;
    return true;
}

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

size_t reg_size(const Registry *registry) {
    return registry->count;
}

Sample *reg_find(Registry *registry, const char *id) {
    size_t index = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Sample *sample) {
    if (reg_find(registry, sample->id) != NULL) return ST_DUPLICATE;
    if (!reg_reserve(registry, registry->count + 1)) return ST_INTERNAL;
    registry->items[registry->count] = *sample;
    registry->count += 1;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Sample *sample) {
    Sample *found = reg_find(registry, sample->id);
    if (found == NULL) return ST_NOT_FOUND;
    *found = *sample;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id) {
    size_t index = 0;
    size_t cursor = 0;
    for (index = 0; index < registry->count; index += 1) {
        if (strcmp(registry->items[index].id, id) == 0) {
            for (cursor = index; cursor + 1 < registry->count; cursor += 1) {
                registry->items[cursor] = registry->items[cursor + 1];
            }
            registry->count -= 1;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}
