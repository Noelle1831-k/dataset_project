#include "app.h"

void store_reset(Store *store) {
    store->rows = 0;
    store->cols = 0;
    store->initialized = false;
    store->piece_count = 0;
    store->history_count = 0;
    memset(store->pieces, 0, sizeof(store->pieces));
    memset(store->slots, 0, sizeof(store->slots));
}

int store_capacity(const Store *store) {
    return store->rows * store->cols;
}

bool store_in_bounds(const Store *store, int row, int col) {
    if (row < 0 || row >= store->rows) {
        return false;
    }
    return col >= 0 && col < store->cols;
}

const char *store_occupant(const Store *store, int row, int col) {
    if (!store_in_bounds(store, row, col)) {
        return "";
    }
    return store->slots[row][col];
}

bool store_is_free(const Store *store, int row, int col) {
    return store_occupant(store, row, col)[0] == '\0';
}

int store_find(const Store *store, const char *pid) {
    for (int index = 0; index < store->piece_count; index += 1) {
        if (strcmp(store->pieces[index].pid, pid) == 0) {
            return index;
        }
    }
    return -1;
}

void store_attach(Store *store, const Piece *piece) {
    if (store->piece_count >= MAX_PIECES) {
        return;
    }
    store->pieces[store->piece_count] = *piece;
    store->piece_count += 1;
}

bool store_detach(Store *store, const char *pid, Piece *removed) {
    int index = store_find(store, pid);
    if (index < 0) {
        return false;
    }
    *removed = store->pieces[index];
    if (removed->pr >= 0) {
        store->slots[removed->pr][removed->pc][0] = '\0';
    }
    for (int pos = index; pos < store->piece_count - 1; pos += 1) {
        store->pieces[pos] = store->pieces[pos + 1];
    }
    store->piece_count -= 1;
    return true;
}

void store_place_at(Store *store, Piece *piece, int row, int col) {
    strcpy(store->slots[row][col], piece->pid);
    piece->pr = row;
    piece->pc = col;
}

void store_unplace(Store *store, Piece *piece) {
    if (piece->pr >= 0) {
        store->slots[piece->pr][piece->pc][0] = '\0';
        piece->pr = -1;
        piece->pc = -1;
    }
}

void store_restore_piece(Store *store, const Piece *snap) {
    if (store->piece_count >= MAX_PIECES) {
        return;
    }
    Piece restored = *snap;
    store->pieces[store->piece_count] = restored;
    Piece *piece = &store->pieces[store->piece_count];
    store->piece_count += 1;
    if (snap->pr >= 0 && store_is_free(store, snap->pr, snap->pc)) {
        store_place_at(store, piece, snap->pr, snap->pc);
    }
}
