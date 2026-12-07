#include "app.h"

int query_slot(const Board *board, int row, int col, int *owner, char *code) {
    int idx = board_index(board, row, col);
    if (idx < 0) {
        strcpy(code, "RANGE");
        return 0;
    }
    *owner = board->slots[idx];
    return 1;
}

int query_piece(const Board *board, int pid, Piece *out, char *code) {
    const Piece *piece = board_piece_const(board, pid);
    if (piece == NULL) {
        strcpy(code, "UNKNOWN_ID");
        return 0;
    }
    *out = *piece;
    return 1;
}

int query_correct(const Board *board) {
    return board_correct_count(board);
}

int query_empty(const Board *board) {
    return board->total - board_placed_count(board);
}

int query_row(const Board *board, int row, int *filled, int *capacity, char *code) {
    int count = 0;
    if (row < 0 || row >= board->rows) {
        strcpy(code, "RANGE");
        return 0;
    }
    for (int col = 0; col < board->cols; col += 1) {
        int idx = row * board->cols + col;
        if (board->slots[idx] != 0) {
            count += 1;
        }
    }
    *filled = count;
    *capacity = board->cols;
    return 1;
}

int query_col(const Board *board, int col, int *filled, int *capacity, char *code) {
    int count = 0;
    if (col < 0 || col >= board->cols) {
        strcpy(code, "RANGE");
        return 0;
    }
    for (int row = 0; row < board->rows; row += 1) {
        int idx = row * board->cols + col;
        if (board->slots[idx] != 0) {
            count += 1;
        }
    }
    *filled = count;
    *capacity = board->rows;
    return 1;
}

int scan_misrotated(const Board *board, int *out, int cap) {
    int count = 0;
    for (int i = 0; i < board->total; i += 1) {
        const Piece *piece = &board->pieces[i];
        int home = 0;
        if (piece->placed < 0) {
            continue;
        }
        home = piece->home_r * board->cols + piece->home_c;
        if (piece->placed != home) {
            continue;
        }
        if (piece->rot == 0) {
            continue;
        }
        if (count >= cap) {
            break;
        }
        out[count] = piece->pid;
        count += 1;
    }
    return count;
}

int scan_neighbours(const Board *board, int row, int col) {
    int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int occupied = 0;
    for (int i = 0; i < 4; i += 1) {
        int nr = row + dirs[i][0];
        int nc = col + dirs[i][1];
        int idx = board_index(board, nr, nc);
        if (idx < 0) {
            continue;
        }
        if (board->slots[idx] != 0) {
            occupied += 1;
        }
    }
    return occupied;
}
