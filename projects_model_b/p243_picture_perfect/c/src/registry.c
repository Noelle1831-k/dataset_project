#include "common.h"

void reg_reset(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
    reg->count = 0;
    reg->placed_count = 0;
}

StatusCode reg_add(Registry *reg, const Piece *piece) {
    if (piece->id < 1 || piece->id >= ID_LIMIT || piece->row < 0 || piece->row > 49 ||
        piece->col < 0 || piece->col > 49) {
        return ST_BAD_ARG;
    }
    if (reg->by_id[piece->id] != NULL) {
        return ST_DUPLICATE_ID;
    }
    const int64_t slot = piece->row * 50 + piece->col;
    if (reg->by_slot[slot] != NULL) {
        return ST_SLOT_TAKEN;
    }
    if (reg->count >= MAX_PIECES) {
        return ST_BAD_ARG;
    }
    Piece *stored = &reg->pieces[reg->count];
    *stored = *piece;
    reg->by_id[stored->id] = stored;
    reg->by_slot[slot] = stored;
    reg->count += 1;
    if (stored->placed) {
        reg->placed_count += 1;
    }
    return ST_OK;
}

Piece *reg_get(Registry *reg, int64_t id) {
    if (id < 1 || id >= ID_LIMIT) {
        return NULL;
    }
    return reg->by_id[id];
}

Piece *reg_at(Registry *reg, int64_t row, int64_t col) {
    if (row < 0 || row > 49 || col < 0 || col > 49) {
        return NULL;
    }
    return reg->by_slot[row * 50 + col];
}

void reg_mark(Registry *reg, Piece *piece, bool flag) {
    if (piece->placed != flag) {
        reg->placed_count += flag ? 1 : -1;
    }
    piece->placed = flag;
}

void reg_recount(Registry *reg) {
    int placed = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->pieces[i].placed) {
            placed += 1;
        }
    }
    reg->placed_count = placed;
}

void reg_counters(const Registry *reg, int64_t *pieces, int64_t *placed, int64_t *idle) {
    *pieces = reg->count;
    *placed = reg->placed_count;
    *idle = reg->count - reg->placed_count;
}
