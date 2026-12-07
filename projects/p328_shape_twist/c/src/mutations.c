#include "app.h"

int placement_error(const Engine *engine, const Cell *cells, int count, int anchor_x, int anchor_y) {
    for (int i = 0; i < count; i++) {
        int cx = anchor_x + cells[i].x;
        int cy = anchor_y + cells[i].y;
        if (!in_bounds(engine, cx, cy)) {
            return ERR_BOUNDS;
        }
        if (!is_target(engine, cx, cy)) {
            return ERR_MISFIT;
        }
    }
    for (int i = 0; i < count; i++) {
        int cx = anchor_x + cells[i].x;
        int cy = anchor_y + cells[i].y;
        if (!is_free(engine, cx, cy)) {
            return ERR_OCCUPIED;
        }
    }
    return ERR_NONE;
}

int register_piece(Engine *engine, const char *id, char kind, int rot, int flip, const Cell *cells, int count) {
    if (piece_index(engine, id) >= 0) {
        return ERR_PIECE;
    }
    if (engine->piece_count == engine->piece_capacity) {
        int next_capacity = engine->piece_capacity * 2;
        Piece *grown = (Piece *)realloc(engine->pieces, (size_t)next_capacity * sizeof(Piece));
        if (grown == NULL) {
            return ERR_PIECE;
        }
        engine->pieces = grown;
        engine->piece_capacity = next_capacity;
    }
    Piece *piece = &engine->pieces[engine->piece_count];
    memset(piece, 0, sizeof(Piece));
    strcpy(piece->id, id);
    piece->kind = kind;
    piece->rot = rot;
    piece->flip = flip;
    piece->cell_count = count;
    piece->placed = false;
    for (int i = 0; i < count; i++) {
        piece->cells[i] = cells[i];
    }
    engine->piece_count++;
    return ERR_NONE;
}

void commit_place(Engine *engine, int index, int anchor_x, int anchor_y) {
    Piece *piece = &engine->pieces[index];
    Cell absolute[MAX_CELLS];
    for (int i = 0; i < piece->cell_count; i++) {
        int cx = anchor_x + piece->cells[i].x;
        int cy = anchor_y + piece->cells[i].y;
        engine->occupied[cy * engine->width + cx] = index + 1;
        absolute[i].x = cx;
        absolute[i].y = cy;
    }
    piece->placed = true;
    record_place(engine, index, absolute, piece->cell_count);
}

const char *mutation_error_name(int code) {
    if (code == ERR_BOUNDS) {
        return "BOUNDS";
    }
    if (code == ERR_MISFIT) {
        return "MISFIT";
    }
    if (code == ERR_OCCUPIED) {
        return "OCCUPIED";
    }
    if (code == ERR_PLACED) {
        return "PLACED";
    }
    if (code == ERR_PLACE) {
        return "PLACE";
    }
    if (code == ERR_UNDO) {
        return "UNDO";
    }
    if (code == ERR_STATE) {
        return "STATE";
    }
    if (code == ERR_CMD) {
        return "CMD";
    }
    return "PIECE";
}
