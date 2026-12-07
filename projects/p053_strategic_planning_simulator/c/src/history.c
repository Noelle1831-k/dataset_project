#include "app.h"

void history_init(History *history) {
    history->size = 0;
}

void history_clear(History *history) {
    int i = 0;
    while (i < history->size) {
        snapshot_free(&history->stack[i]);
        i += 1;
    }
    history->size = 0;
}

void history_push(History *history, const Snapshot *snap) {
    if (history->size >= HISTORY_CAP) {
        snapshot_free(&history->stack[0]);
        int i = 0;
        while (i + 1 < history->size) {
            history->stack[i] = history->stack[i + 1];
            i += 1;
        }
        history->size -= 1;
    }
    history->stack[history->size] = *snap;
    history->size += 1;
}

int history_undo(History *history, Store *store) {
    if (history->size <= 0) {
        return 0;
    }
    history->size -= 1;
    Snapshot snap = history->stack[history->size];
    store_restore(store, &snap);
    snapshot_free(&history->stack[history->size]);
    return 1;
}
