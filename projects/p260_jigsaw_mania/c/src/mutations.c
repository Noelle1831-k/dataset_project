#include "app.h"

void recompute_lock(Piece *piece) {
    if (piece->placed >= 0 && piece->rot == 0) {
        piece->locked = 1;
    } else {
        piece->locked = 0;
    }
}

int create_board(Board *board, History *history, int rows, int cols) {
    board_free(board);
    history_clear(history);
    return board_init(board, rows, cols);
}

int do_place(Board *board, History *history, int pid, int row, int col, int rot, char *code) {
    Piece *piece = board_piece(board, pid);
    int idx = 0;
    int owner = 0;
    int old_slot = 0;
    int old_rot = 0;
    if (piece == NULL) {
        strcpy(code, "UNKNOWN_ID");
        return 0;
    }
    idx = board_index(board, row, col);
    if (idx < 0) {
        strcpy(code, "RANGE");
        return 0;
    }
    owner = board->slots[idx];
    if (owner != 0 && owner != pid) {
        strcpy(code, "OCCUPIED");
        return 0;
    }
    old_slot = piece->placed;
    old_rot = piece->rot;
    board_attach(board, pid, row, col);
    piece->rot = rot;
    if (piece->locked == 0 && piece->placed >= 0 && piece->rot == 0) {
        piece->locked = 1;
    }
    history_record_place(history, pid, old_slot, old_rot);
    return 1;
}

int do_rotate(Board *board, History *history, int pid, int delta, char *code) {
    Piece *piece = board_piece(board, pid);
    int old_rot = 0;
    int next = 0;
    if (piece == NULL) {
        strcpy(code, "UNKNOWN_ID");
        return 0;
    }
    old_rot = piece->rot;
    next = (old_rot + delta) % 360;
    if (next < 0) {
        next += 360;
    }
    piece->rot = next;
    if (piece->locked == 0 && piece->placed >= 0 && piece->rot == 0) {
        piece->locked = 1;
    }
    history_record_rotate(history, pid, old_rot);
    return 1;
}

int do_hint(Board *board, History *history, int pid, int *flag, char *code) {
    Piece *piece = board_piece(board, pid);
    if (piece == NULL) {
        strcpy(code, "UNKNOWN_ID");
        return 0;
    }
    if (piece->placed >= 0 && piece->rot == 0) {
        *flag = 1;
    } else {
        *flag = 0;
    }
    history_record_hint(history, pid);
    return 1;
}

void reverse_place(Board *board, const HistoryEntry *entry) {
    Piece *piece = board_piece(board, entry->pid);
    if (piece == NULL) {
        return;
    }
    if (piece->placed >= 0) {
        board->slots[piece->placed] = 0;
    }
    piece->placed = entry->slot;
    piece->rot = entry->rot;
    if (entry->slot >= 0) {
        board->slots[entry->slot] = entry->pid;
    }
    recompute_lock(piece);
}

void reverse_rotate(Board *board, const HistoryEntry *entry) {
    Piece *piece = board_piece(board, entry->pid);
    if (piece == NULL) {
        return;
    }
    piece->rot = entry->rot;
    recompute_lock(piece);
}
