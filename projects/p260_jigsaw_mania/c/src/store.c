#include "app.h"

int board_init(Board *board, int rows, int cols) {
    int pid = 0;
    int row = 0;
    int col = 0;
    board->rows = rows;
    board->cols = cols;
    board->total = rows * cols;
    board->slots = (int *)malloc(sizeof(int) * (size_t)board->total);
    board->pieces = (Piece *)malloc(sizeof(Piece) * (size_t)board->total);
    if (board->slots == NULL || board->pieces == NULL) {
        free(board->slots);
        free(board->pieces);
        board->slots = NULL;
        board->pieces = NULL;
        board->total = 0;
        return 0;
    }
    for (int i = 0; i < board->total; i += 1) {
        board->slots[i] = 0;
    }
    pid = 1;
    for (row = 0; row < rows; row += 1) {
        for (col = 0; col < cols; col += 1) {
            Piece *piece = &board->pieces[pid - 1];
            piece->pid = pid;
            piece->home_r = row;
            piece->home_c = col;
            piece->rot = 0;
            piece->placed = -1;
            piece->locked = 0;
            pid += 1;
        }
    }
    return 1;
}

void board_free(Board *board) {
    if (board->slots != NULL) {
        free(board->slots);
        board->slots = NULL;
    }
    if (board->pieces != NULL) {
        free(board->pieces);
        board->pieces = NULL;
    }
    board->total = 0;
}

int board_index(const Board *board, int row, int col) {
    if (row < 0 || col < 0) {
        return -1;
    }
    if (row >= board->rows || col >= board->cols) {
        return -1;
    }
    return row * board->cols + col;
}

Piece *board_piece(Board *board, int pid) {
    if (pid < 1 || pid > board->total) {
        return NULL;
    }
    return &board->pieces[pid - 1];
}

const Piece *board_piece_const(const Board *board, int pid) {
    if (pid < 1 || pid > board->total) {
        return NULL;
    }
    return &board->pieces[pid - 1];
}

int board_slot_owner(const Board *board, int row, int col) {
    int idx = board_index(board, row, col);
    if (idx < 0) {
        return 0;
    }
    return board->slots[idx];
}

int board_placed_count(const Board *board) {
    int count = 0;
    for (int i = 0; i < board->total; i += 1) {
        if (board->pieces[i].placed >= 0) {
            count += 1;
        }
    }
    return count;
}

int board_correct_count(const Board *board) {
    int count = 0;
    for (int i = 0; i < board->total; i += 1) {
        const Piece *piece = &board->pieces[i];
        if (piece->placed >= 0 && piece->rot == 0) {
            count += 1;
        }
    }
    return count;
}

int board_rotation_sum(const Board *board) {
    int total = 0;
    for (int i = 0; i < board->total; i += 1) {
        total += board->pieces[i].rot;
    }
    return total;
}

int board_detach(Board *board, int pid) {
    Piece *piece = board_piece(board, pid);
    if (piece == NULL) {
        return 0;
    }
    if (piece->placed >= 0) {
        board->slots[piece->placed] = 0;
        piece->placed = -1;
    }
    return 1;
}

int board_attach(Board *board, int pid, int row, int col) {
    Piece *piece = board_piece(board, pid);
    int idx = board_index(board, row, col);
    if (piece == NULL || idx < 0) {
        return 0;
    }
    board_detach(board, pid);
    piece->placed = idx;
    board->slots[idx] = pid;
    return 1;
}
