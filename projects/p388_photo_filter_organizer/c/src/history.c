#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push(History *history, const Store *store) {
    if (history->count >= MAX_HISTORY) {
        for (int idx = 0; idx + 1 < history->count; idx += 1) {
            history->snaps[idx] = history->snaps[idx + 1];
        }
        history->count -= 1;
    }
    store_clone(&history->snaps[history->count], store);
    history->count += 1;
}

int history_count(const History *history) {
    return history->count;
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return -1;
    }
    history->count -= 1;
    store_clone(store, &history->snaps[history->count]);
    return history->count;
}
