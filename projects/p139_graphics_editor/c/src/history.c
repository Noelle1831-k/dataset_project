#include "app.h"

void history_init(History *history, Store *store) {
    history->store = store;
    history->count = 0;
    for (int i = 0; i < GFX_MAX_HISTORY; ++i) {
        history->frames[i].items = NULL;
        history->frames[i].count = 0;
    }
}

void history_push(History *history) {
    if (history->count >= GFX_MAX_HISTORY) {
        snapshot_free(&history->frames[0]);
        for (int i = 1; i < history->count; ++i) {
            history->frames[i - 1] = history->frames[i];
        }
        history->count -= 1;
    }
    Snapshot snap = store_capture(history->store);
    history->frames[history->count] = snap;
    history->count += 1;
}

bool history_drop(History *history) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    snapshot_free(&history->frames[history->count]);
    return true;
}

bool history_undo(History *history) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    Snapshot snap = history->frames[history->count];
    store_restore(history->store, &snap);
    snapshot_free(&history->frames[history->count]);
    return true;
}

void history_free(History *history) {
    for (int i = 0; i < history->count; ++i) {
        snapshot_free(&history->frames[i]);
    }
    history->count = 0;
}
