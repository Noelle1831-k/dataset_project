#include "common.h"

int dom_kind_multiplier(Kind kind) {
    if (kind == KIND_BONUS) {
        return 2;
    }
    if (kind == KIND_TRAP) {
        return -1;
    }
    return 1;
}

const char *dom_kind_text(Kind kind) {
    if (kind == KIND_BONUS) {
        return "BONUS";
    }
    if (kind == KIND_TRAP) {
        return "TRAP";
    }
    return "TILE";
}

const char *dom_status_text(PieceStatus status) {
    return status == PIECE_PLAYED ? "PLAYED" : "STAGED";
}

int dom_status_code(PieceStatus status) {
    return status == PIECE_PLAYED ? 1 : 0;
}

int64_t dom_points(const Piece *piece) {
    return (int64_t)piece->value * dom_kind_multiplier(piece->kind);
}

StatusCode dom_make_piece(const char *id, int x, int y, int value, int cost,
                          Kind kind, Piece *out) {
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "%s", id);
    out->x = x;
    out->y = y;
    out->value = value;
    out->cost = cost;
    out->kind = kind;
    out->status = PIECE_STAGED;
    return dom_check_invariants(out, MAX_ROWS, MAX_COLS);
}

StatusCode dom_check_invariants(const Piece *piece, int rows, int cols) {
    if (piece->x < 0 || piece->x >= rows || piece->y < 0 ||
        piece->y >= cols) {
        return ST_BOUNDS;
    }
    if (piece->value < 1 || piece->value > 999 || piece->cost < 1 ||
        piece->cost > 200) {
        return ST_BOUNDS;
    }
    if (piece->kind != KIND_TILE && piece->kind != KIND_BONUS &&
        piece->kind != KIND_TRAP) {
        return ST_BOUNDS;
    }
    return ST_OK;
}
