#include "common.h"

void reg_init(Registry *registry) {
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

void reg_free(Registry *registry) {
    for (size_t index = 0; index < registry->count; index++) {
        dom_free(&registry->items[index]);
    }
    free(registry->items);
    registry->items = NULL;
    registry->count = 0;
    registry->cap = 0;
}

size_t reg_count(Registry *registry) {
    return registry->count;
}

bool reg_has(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return true;
        }
    }
    return false;
}

Image *reg_find(Registry *registry, const char *id) {
    for (size_t index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return &registry->items[index];
        }
    }
    return NULL;
}

static bool reg_reserve(Registry *registry) {
    if (registry->count < registry->cap) {
        return true;
    }
    size_t next = registry->cap == 0 ? 8 : registry->cap * 2;
    Image *items = (Image *)realloc(registry->items, next * sizeof(Image));
    if (items == NULL) {
        return false;
    }
    registry->items = items;
    registry->cap = next;
    return true;
}

bool reg_add(Registry *registry, const Image *image) {
    if (reg_has(registry, image->id) || !reg_reserve(registry)) {
        return false;
    }
    Image copy = dom_clone(image);
    if (copy.px == NULL) {
        return false;
    }
    registry->items[registry->count++] = copy;
    return true;
}

void reg_put(Registry *registry, const Image *image) {
    Image copy = dom_clone(image);
    if (copy.px == NULL) {
        return;
    }
    Image *existing = reg_find(registry, image->id);
    if (existing != NULL) {
        dom_free(existing);
        *existing = copy;
        return;
    }
    if (!reg_reserve(registry)) {
        dom_free(&copy);
        return;
    }
    registry->items[registry->count++] = copy;
}

size_t reg_collect(Registry *registry, Image **out, int cap) {
    size_t written = 0;
    for (size_t index = 0; index < registry->count && (int)written < cap; index++) {
        out[written++] = &registry->items[index];
    }
    return written;
}
