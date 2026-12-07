#include "app.h"

void remember(Store *store) {
    if (store->history_count >= MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; ++i) {
            store->history[i - 1] = store->history[i];
        }
        store->history_count = MAX_HISTORY - 1;
    }
    take_snapshot(store, &store->history[store->history_count]);
    store->history_count += 1;
}

void handle_undo(Store *store, char **args, int argc) {
    if (argc != 1) {
        emit_error("SYNTAX");
        return;
    }
    long long steps = 0;
    if (!parse_int(args[0], 1, MAX_HISTORY, &steps)) {
        emit_error("ARG");
        return;
    }
    if (store->history_count == 0) {
        emit_error("UNDO");
        return;
    }
    int applied = 0;
    while (applied < (int)steps && store->history_count > 0) {
        store->history_count -= 1;
        restore_snapshot(store, &store->history[store->history_count]);
        applied += 1;
    }
    printf("OK UNDO %d\n", applied);
}
