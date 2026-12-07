#include "app.h"

void history_init(History *history) {
    for (int i = 0; i < HISTORY_LIMIT; i += 1) {
        store_init(&history->frames[i]);
    }
    history->depth = 0;
}

void history_free(History *history) {
    for (int i = 0; i < HISTORY_LIMIT; i += 1) {
        store_free(&history->frames[i]);
    }
    history->depth = 0;
}

void history_push(History *history, Store *snapshot) {
    if (history->depth >= HISTORY_LIMIT) {
        store_free(&history->frames[0]);
        for (int i = 1; i < HISTORY_LIMIT; i += 1) {
            history->frames[i - 1] = history->frames[i];
        }
        store_init(&history->frames[HISTORY_LIMIT - 1]);
        history->depth = HISTORY_LIMIT - 1;
    }
    history->frames[history->depth] = *snapshot;
    store_init(snapshot);
    history->depth += 1;
}

bool history_undo(History *history, Store *store) {
    if (history->depth == 0) {
        return false;
    }
    history->depth -= 1;
    store_assign(store, &history->frames[history->depth]);
    store_free(&history->frames[history->depth]);
    return true;
}
