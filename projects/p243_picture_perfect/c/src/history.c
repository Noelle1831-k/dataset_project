#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void record(Store *store, const Entry *entry) {
    if (store->history_count >= MAX_HISTORY) {
        return;
    }
    store->history[store->history_count] = *entry;
    store->history_count += 1;
}

static void undo_place(Store *store, const Entry *entry) {
    int index = store_find(store, entry->pid);
    Piece *piece;
    if (index < 0) {
        return;
    }
    piece = &store->pieces[index];
    if (piece->pr >= 0) {
        store_unplace(store, piece);
    }
    if (entry->pr < 0) {
        return;
    }
    if (store_is_free(store, entry->pr, entry->pc)) {
        store_place_at(store, piece, entry->pr, entry->pc);
    }
}

void undo_one(Store *store) {
    Entry *entry;
    Piece removed;
    int index;
    if (store->history_count <= 0) {
        return;
    }
    store->history_count -= 1;
    entry = &store->history[store->history_count];
    if (strcmp(entry->kind, "add") == 0) {
        if (store_detach(store, entry->pid, &removed)) {
            return;
        }
        return;
    }
    if (strcmp(entry->kind, "place") == 0) {
        undo_place(store, entry);
        return;
    }
    if (strcmp(entry->kind, "turn") == 0) {
        index = store_find(store, entry->pid);
        if (index >= 0) {
            store->pieces[index].rot = entry->rot;
        }
        return;
    }
    if (strcmp(entry->kind, "remove") == 0) {
        store_restore_piece(store, &entry->snap);
    }
}

void cmd_undo(Store *store, int argc, char tokens[][MAX_TOKEN_LEN]) {
    long count = 0;
    long steps;
    int done = 0;
    if (argc != 2) {
        fail("ARGS");
        return;
    }
    if (!store->initialized) {
        fail("NO_BOARD");
        return;
    }
    if (!parse_int(tokens[1], &count)) {
        fail("ARGS");
        return;
    }
    if (count < 1) {
        fail("RANGE");
        return;
    }
    if (store->history_count == 0) {
        fail("NO_HISTORY");
        return;
    }
    steps = count;
    if (steps > store->history_count) {
        steps = store->history_count;
    }
    while (done < steps) {
        undo_one(store);
        done += 1;
    }
    printf("OK UNDO %d\n", done);
}
