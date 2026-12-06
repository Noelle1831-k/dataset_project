#include "app.h"

void history_init(History *history) {
    history->count = 0;
    history->depth_limit = MAX_HISTORY;
}

int history_record(History *history, const Frame *frame) {
    if (frame == NULL) {
        return 0;
    }
    if (history->count >= history->depth_limit) {
        for (int i = 0; i < history->count - 1; i += 1) {
            history->frames[i] = history->frames[i + 1];
        }
        history->count -= 1;
    }
    history->frames[history->count] = *frame;
    history->count += 1;
    return 1;
}

int history_empty(const History *history) {
    return history->count == 0;
}

int history_undo(History *history, Store *store, Frame *out) {
    if (history->count == 0) {
        return 0;
    }
    Frame entry = history->frames[history->count - 1];
    history->count -= 1;
    if (entry.had_prev) {
        store_put(store, &entry.prev);
    } else {
        store_remove(store, entry.id);
    }
    *out = entry;
    return 1;
}
