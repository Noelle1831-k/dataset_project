#include "app.h"

void record_drift(Store *store, const Car *car) {
    Snapshot snapshot;
    make_snapshot(store, car, &snapshot);
    push_snapshot(store, &snapshot);
}

int undo_depth(const Store *store) {
    return store->history_count;
}

void cmd_undo(char tokens[][TOKEN_LEN], int count, Store *store, char *out) {
    if (!store->ready) {
        strcpy(out, "ERR NO_INIT");
        return;
    }
    if (count != 2) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int steps = 0;
    if (!parse_int(tokens[1], &steps)) {
        strcpy(out, "ERR ARG");
        return;
    }
    if (!in_range(steps, 1, 100)) {
        strcpy(out, "ERR ARG");
        return;
    }
    int depth = undo_depth(store);
    if (steps > depth) {
        strcpy(out, "ERR UNDO");
        return;
    }
    for (int i = 0; i < steps; ++i) {
        Snapshot snapshot = store->history[store->history_count - 1];
        store->history_count -= 1;
        restore_snapshot(store, &snapshot);
    }
    snprintf(out, TEXT_LEN, "OK UNDO n=%d seq=%d pos=%d score=%d",
             steps, store->seq, store->pos, store->score);
}
