#include "common.h"

Piece *reg_find(Registry *registry, const char *id) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (strcmp(registry->pieces[i].id, id) == 0) return &registry->pieces[i];
    }
    return NULL;
}

Piece *reg_occupant(Registry *registry, int slot) {
    int i;
    for (i = 0; i < registry->count; ++i) {
        if (registry->pieces[i].slot == slot) return &registry->pieces[i];
    }
    return NULL;
}

int reg_add(Registry *registry, const Piece *piece) {
    if (registry->count >= MAX_PIECES) return 0;
    registry->pieces[registry->count] = *piece;
    registry->count++;
    return 1;
}

void reg_place(Piece *piece, int slot, int rot) {
    piece->slot = slot;
    piece->rot = rot;
    piece->moves++;
}

int reg_size(const Registry *registry) {
    return registry->count;
}
