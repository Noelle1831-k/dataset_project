#include "common.h"

void reg_clear(Registry *registry) {
    registry->count = 0;
}

int reg_count(const Registry *registry) {
    return registry->count;
}

int reg_index(const Registry *registry, const char *ident) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->items[i].id, ident) == 0) return i;
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const Piece *piece) {
    if (reg_index(registry, piece->id) >= 0) return ST_DUP;
    if (registry->count >= MAX_PIECES) return ST_CAPACITY;
    registry->items[registry->count] = *piece;
    ++registry->count;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Piece *piece) {
    int index = reg_index(registry, piece->id);
    if (index < 0) return ST_NOT_FOUND;
    registry->items[index] = *piece;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *ident, Piece *out) {
    int index = reg_index(registry, ident);
    int i;
    if (index < 0) return ST_NOT_FOUND;
    if (out != NULL) *out = registry->items[index];
    for (i = index + 1; i < registry->count; ++i) {
        registry->items[i - 1] = registry->items[i];
    }
    --registry->count;
    return ST_OK;
}

int reg_owner_at(const Registry *registry, int x, int y, const char *ignore) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        const Piece *piece = &registry->items[i];
        if (ignore != NULL && strcmp(piece->id, ignore) == 0) continue;
        if (piece->x == x && piece->y == y) return i;
    }
    return -1;
}
