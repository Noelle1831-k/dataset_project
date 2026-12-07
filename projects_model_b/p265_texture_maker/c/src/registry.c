#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

bool reg_has(const Registry *registry, const char *ident) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].ident, ident) == 0) return true;
    }
    return false;
}

StatusCode reg_add(Registry *registry, Texture *texture) {
    if (reg_has(registry, texture->ident)) return ST_EXISTS;
    if (registry->count >= MAX_TEXTURES) return ST_LIMIT;
    registry->items[registry->count] = *texture;
    registry->count++;
    registry->created++;
    return ST_OK;
}

StatusCode reg_get(Registry *registry, const char *ident, Texture **out) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].ident, ident) == 0) {
            *out = &registry->items[i];
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

static int reg_compare(const void *left, const void *right) {
    const Texture *a = *(Texture *const *)left;
    const Texture *b = *(Texture *const *)right;
    return strcmp(a->ident, b->ident);
}

int reg_all(Registry *registry, Texture **out, int capacity) {
    int count = registry->count < capacity ? registry->count : capacity;
    for (int i = 0; i < count; i++) out[i] = &registry->items[i];
    qsort(out, (size_t)count, sizeof(Texture *), reg_compare);
    return count;
}

int reg_count(const Registry *registry) {
    return registry->count;
}
