#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

int history_depth(const History *history) {
    return history->count;
}

void history_record(History *history, const Store *store) {
    int depth = history_depth(history);
    if (depth >= HISTORY_LIMIT) {
        for (int i = 1; i < depth; i += 1) {
            history->frames[i - 1] = history->frames[i];
        }
        depth -= 1;
        history->count = depth;
    }
    store_snapshot(store, &history->frames[history->count]);
    history->count += 1;
}

bool history_undo(History *history, Store *store) {
    if (history_depth(history) == 0) {
        return false;
    }
    history->count -= 1;
    store_restore(store, &history->frames[history->count]);
    return true;
}
