#include "common.h"

void dom_build_piece(Piece *piece, int64_t id, int64_t row, int64_t col, const int64_t edges[4]) {
    piece->id = id;
    piece->row = row;
    piece->col = col;
    piece->rot = 0;
    piece->placed = false;
    piece->fit = 0;
    for (int i = 0; i < 4; ++i) {
        piece->edges[i] = edges[i];
    }
}

int64_t dom_edge_on(const Piece *piece, int side) {
    int index = (side - (int)piece->rot) % 4;
    if (index < 0) {
        index += 4;
    }
    return piece->edges[index];
}

void dom_neighbour_slot(int64_t row, int64_t col, int side, int64_t *next_row, int64_t *next_col,
                        bool *inside) {
    *next_row = row;
    *next_col = col;
    if (side == 0) {
        *next_row -= 1;
    } else if (side == 1) {
        *next_col += 1;
    } else if (side == 2) {
        *next_row += 1;
    } else {
        *next_col -= 1;
    }
    *inside = *next_row >= 0 && *next_col >= 0 && *next_row <= 49 && *next_col <= 49;
}

int dom_opposite(int side) {
    return (side + 2) % 4;
}

int64_t dom_evaluate_fit(const Piece *piece, const Registry *reg) {
    int64_t total = 0;
    for (int side = 0; side < 4; ++side) {
        int64_t next_row = 0;
        int64_t next_col = 0;
        bool inside = false;
        dom_neighbour_slot(piece->row, piece->col, side, &next_row, &next_col, &inside);
        if (!inside) {
            continue;
        }
        const Piece *other = reg_at((Registry *)reg, next_row, next_col);
        if (other == NULL || !other->placed) {
            continue;
        }
        if (dom_edge_on(piece, side) == dom_edge_on(other, dom_opposite(side))) {
            total += 25;
        } else {
            total -= 15;
        }
    }
    if (total < 0) {
        return 0;
    }
    if (total > 100) {
        return 100;
    }
    return total;
}

int64_t dom_grade(int64_t fit) {
    int64_t band = 0;
    if (fit >= 25) {
        band += 1;
    }
    if (fit >= 50) {
        band += 1;
    }
    if (fit >= 75) {
        band += 1;
    }
    return band;
}
