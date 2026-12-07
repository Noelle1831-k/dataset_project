#include "common.h"

void reg_reset(Registry *reg, int rows, int cols) {
    reg->rows = rows;
    reg->cols = cols;
    reg->count = 0;
    reg->occupied = 0;
    for (int x = 0; x < MAX_ROWS; ++x) {
        for (int y = 0; y < MAX_COLS; ++y) {
            reg->cell[x][y] = -1;
        }
    }
}

StatusCode reg_add(Registry *reg, const Piece *piece) {
    if (reg->count >= MAX_PIECES) {
        return ST_CAPACITY;
    }
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, piece->id) == 0) {
            return ST_DUP_ID;
        }
    }
    reg->items[reg->count] = *piece;
    ++reg->count;
    return ST_OK;
}

Piece *reg_find(Registry *reg, const char *id) {
    for (int i = 0; i < reg->count; ++i) {
        if (strcmp(reg->items[i].id, id) == 0) {
            return &reg->items[i];
        }
    }
    return NULL;
}

bool reg_cell_owner(const Registry *reg, int x, int y) {
    return reg->cell[x][y] >= 0;
}

StatusCode reg_reserve(Registry *reg, Piece *piece) {
    if (reg->cell[piece->x][piece->y] >= 0) {
        return ST_OCCUPIED;
    }
    const int index = (int)(piece - reg->items);
    reg->cell[piece->x][piece->y] = index;
    ++reg->occupied;
    piece->status = PIECE_PLAYED;
    return ST_OK;
}

void reg_release(Registry *reg, Piece *piece) {
    const int index = (int)(piece - reg->items);
    if (reg->cell[piece->x][piece->y] == index) {
        reg->cell[piece->x][piece->y] = -1;
        --reg->occupied;
    }
    piece->status = PIECE_STAGED;
    piece->played_tick = 0;
}

size_t reg_status_count(const Registry *reg, PieceStatus status) {
    size_t count = 0;
    for (int i = 0; i < reg->count; ++i) {
        if (reg->items[i].status == status) {
            ++count;
        }
    }
    return count;
}

size_t reg_played_count(const Registry *reg) {
    return (size_t)reg->occupied;
}
