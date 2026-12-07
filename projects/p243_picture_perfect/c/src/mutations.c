#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_init(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long rows = 0;
    long cols = 0;
    if (argc != 3) {
        fail("ARGS");
        return;
    }
    if (!parse_int(tokens[1], &rows) || !parse_int(tokens[2], &cols)) {
        fail("ARGS");
        return;
    }
    if (rows < 1 || rows > 12 || cols < 1 || cols > 12) {
        fail("RANGE");
        return;
    }
    store_reset(store);
    store->rows = (int)rows;
    store->cols = (int)cols;
    store->initialized = true;
    printf("OK INIT %d %d\n", store->rows, store->cols);
}

void cmd_add(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long trow = 0;
    long tcol = 0;
    long rot = 0;
    long tone = 0;
    Piece piece;
    Entry entry;
    if (argc != 6) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    if (!is_ident(tokens[1])) {
        fail("ARGS");
        return;
    }
    if (!parse_int(tokens[2], &trow) || !parse_int(tokens[3], &tcol) ||
        !parse_int(tokens[4], &rot) || !parse_int(tokens[5], &tone)) {
        fail("ARGS");
        return;
    }
    if (trow < 0 || trow >= store->rows || tcol < 0 || tcol >= store->cols) {
        fail("RANGE");
        return;
    }
    if (rot < 0 || rot > 3 || tone < 0 || tone > 99) {
        fail("RANGE");
        return;
    }
    if (store_find(store, tokens[1]) >= 0) {
        fail("DUP_ID");
        return;
    }
    if (store->piece_count >= store_capacity(store)) {
        fail("FULL");
        return;
    }
    memset(&piece, 0, sizeof(piece));
    snprintf(piece.pid, ID_LEN, "%s", tokens[1]);
    piece.trow = (int)trow;
    piece.tcol = (int)tcol;
    piece.base = (int)rot;
    piece.rot = (int)rot;
    piece.tone = (int)tone;
    piece.pr = -1;
    piece.pc = -1;
    store_attach(store, &piece);
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.kind, sizeof(entry.kind), "add");
    snprintf(entry.pid, ID_LEN, "%s", tokens[1]);
    record(store, &entry);
    printf("OK ADD %s\n", tokens[1]);
}

void cmd_place(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long row = 0;
    long col = 0;
    int index;
    Piece *piece;
    const char *other;
    Entry entry;
    if (argc != 4) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    if (!parse_int(tokens[2], &row) || !parse_int(tokens[3], &col)) {
        fail("ARGS");
        return;
    }
    if (row < 0 || row >= store->rows || col < 0 || col >= store->cols) {
        fail("RANGE");
        return;
    }
    index = store_find(store, tokens[1]);
    if (index < 0) {
        fail("NO_PIECE");
        return;
    }
    piece = &store->pieces[index];
    if (piece->pr == row && piece->pc == col) {
        printf("OK PLACE %s %ld %ld\n", tokens[1], row, col);
        return;
    }
    other = store_occupant(store, (int)row, (int)col);
    if (other[0] != '\0' && strcmp(other, tokens[1]) != 0) {
        fail("SLOT_TAKEN");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.kind, sizeof(entry.kind), "place");
    snprintf(entry.pid, ID_LEN, "%s", tokens[1]);
    entry.pr = piece->pr;
    entry.pc = piece->pc;
    record(store, &entry);
    store_unplace(store, piece);
    store_place_at(store, piece, (int)row, (int)col);
    printf("OK PLACE %s %ld %ld\n", tokens[1], row, col);
}

void cmd_turn(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long q = 0;
    int index;
    int next;
    Piece *piece;
    Entry entry;
    if (argc != 3) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    if (!parse_int(tokens[2], &q)) {
        fail("ARGS");
        return;
    }
    if (q < -3 || q > 3) {
        fail("RANGE");
        return;
    }
    index = store_find(store, tokens[1]);
    if (index < 0) {
        fail("NO_PIECE");
        return;
    }
    piece = &store->pieces[index];
    if (q == 0) {
        printf("OK TURN %s %d\n", tokens[1], piece->rot);
        return;
    }
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.kind, sizeof(entry.kind), "turn");
    snprintf(entry.pid, ID_LEN, "%s", tokens[1]);
    entry.rot = piece->rot;
    record(store, &entry);
    next = (piece->rot + (int)q) % 4;
    if (next < 0) {
        next += 4;
    }
    piece->rot = next;
    printf("OK TURN %s %d\n", tokens[1], piece->rot);
}

void cmd_remove(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    Piece removed;
    Entry entry;
    int index;
    if (argc != 2) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    index = store_find(store, tokens[1]);
    if (index < 0) {
        fail("NO_PIECE");
        return;
    }
    if (!store_detach(store, tokens[1], &removed)) {
        fail("NO_PIECE");
        return;
    }
    memset(&entry, 0, sizeof(entry));
    snprintf(entry.kind, sizeof(entry.kind), "remove");
    snprintf(entry.pid, ID_LEN, "%s", tokens[1]);
    entry.snap = removed;
    entry.has_snap = true;
    record(store, &entry);
    printf("OK REMOVE %s\n", tokens[1]);
}
