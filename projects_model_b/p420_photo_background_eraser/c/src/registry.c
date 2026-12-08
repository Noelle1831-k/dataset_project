#include "common.h"

void reg_init(Registry *registry)
{
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry)
{
    for (int index = 0; index < registry->count; index++) {
        dom_free(registry->items[index]);
    }
    free(registry->items);
    reg_init(registry);
}

bool reg_add(Registry *registry, Image *image)
{
    if (reg_find(registry, image->id) != NULL) {
        return false;
    }
    if (registry->count == registry->cap) {
        int next_cap = registry->cap == 0 ? 8 : registry->cap * 2;
        Image **next = (Image **)realloc(registry->items,
                                         (size_t)next_cap * sizeof(Image *));
        if (next == NULL) {
            err_set("INTERNAL");
            return false;
        }
        registry->items = next;
        registry->cap = next_cap;
    }
    registry->items[registry->count++] = image;
    return true;
}

Image *reg_find(Registry *registry, const char *id)
{
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index]->id, id) == 0) {
            return registry->items[index];
        }
    }
    return NULL;
}

Image *reg_at(Registry *registry, int index)
{
    if (index < 0 || index >= registry->count) {
        return NULL;
    }
    return registry->items[index];
}

size_t reg_count(const Registry *registry)
{
    return (size_t)registry->count;
}
