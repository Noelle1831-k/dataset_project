#include "common.h"

StatusCode dom_puzzle_init(Puzzle *puzzle, int rows, int cols) {
    int total;
    if (puzzle == NULL) return ST_BAD_ARG;
    if (rows < 1 || cols < 1 || rows > MAX_ROWS || cols > MAX_COLS) return ST_BAD_ARG;
    total = rows * cols;
    memset(puzzle, 0, sizeof(*puzzle));
    puzzle->rows = rows;
    puzzle->cols = cols;
    puzzle->slots = 0;
    (void)total;
    return ST_OK;
}

int dom_capacity(const Puzzle *puzzle) {
    return puzzle->rows * puzzle->cols + 8;
}

bool dom_valid_id(const char *ident) {
    size_t i;
    size_t len;
    if (ident == NULL) return false;
    len = strlen(ident);
    if (len < 1 || len > 12) return false;
    for (i = 0; i < len; ++i) {
        char ch = ident[i];
        if (!isalnum((unsigned char)ch) && ch != '_') return false;
    }
    return true;
}

StatusCode dom_build_piece(const char *ident, int shape, int x, int y, int rot,
                           const Puzzle *puzzle, Piece *out) {
    if (!dom_valid_id(ident)) return ST_ID;
    if (shape < SHAPE_SQUARE || shape > SHAPE_CIRCLE) return ST_SHAPE;
    if (x < 0 || y < 0 || x >= puzzle->cols || y >= puzzle->rows) return ST_BOUNDS;
    if (rot < 0 || rot > 3) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    strcpy(out->id, ident);
    out->shape = shape;
    out->x = x;
    out->y = y;
    out->rot = rot;
    return ST_OK;
}

void dom_copy_piece(Piece *dest, const Piece *src) {
    *dest = *src;
}

const char *dom_shape_name(int shape) {
    switch (shape) {
        case SHAPE_SQUARE: return "SQUARE";
        case SHAPE_TRIANGLE: return "TRIANGLE";
        case SHAPE_CIRCLE: return "CIRCLE";
        default: return "NONE";
    }
}

const char *dom_class_name(int cls) {
    switch (cls) {
        case CLASS_EXACT: return "EXACT";
        case CLASS_PARTIAL: return "PARTIAL";
        case CLASS_MISMATCH: return "MISMATCH";
        default: return "OFF";
    }
}

int dom_fit(const Piece *piece, const Puzzle *puzzle) {
    int idx;
    int target_shape;
    if (piece->x < 0 || piece->y < 0 || piece->x >= puzzle->cols || piece->y >= puzzle->rows) {
        return CLASS_OFF;
    }
    idx = piece->y * puzzle->cols + piece->x;
    target_shape = puzzle->slot_shape[idx];
    if (target_shape == SHAPE_EMPTY) return CLASS_OFF;
    if (target_shape != piece->shape) return CLASS_MISMATCH;
    if (puzzle->slot_rot[idx] == piece->rot) return CLASS_EXACT;
    return CLASS_PARTIAL;
}

const char *dom_state_name(int piece_count, int exact, int slots) {
    if (piece_count == 0) return "EMPTY";
    if (exact == slots && piece_count == slots) return "SOLVED";
    return "ACTIVE";
}
