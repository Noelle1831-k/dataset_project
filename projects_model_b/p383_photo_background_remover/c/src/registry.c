/* Indexed photo repository with ordered iteration and ownership cleanup. */

#include "common.h"

void reg_init(Registry *registry)
{
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

void reg_free(Registry *registry)
{
    for (size_t i = 0; i < registry->count; ++i) {
        dom_photo_free(registry->items[i]);
    }
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->capacity = 0;
}

static bool reg_grow(Registry *registry)
{
    size_t next = registry->capacity == 0 ? 8 : registry->capacity * 2;
    Photo **items = (Photo **)realloc(registry->items, next * sizeof(Photo *));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->capacity = next;
    return true;
}

bool reg_add(Registry *registry, Photo *photo)
{
    if (reg_find(registry, photo->id) != NULL) {
        return false;
    }
    if (registry->count == registry->capacity && !reg_grow(registry)) {
        return false;
    }
    registry->items[registry->count] = photo;
    registry->count += 1;
    return true;
}

Photo *reg_find(const Registry *registry, const char *id)
{
    for (size_t i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i]->id, id) == 0) {
            return registry->items[i];
        }
    }
    return NULL;
}

Photo *reg_get(const Registry *registry, size_t index)
{
    return registry->items[index];
}

size_t reg_count(const Registry *registry)
{
    return registry->count;
}
