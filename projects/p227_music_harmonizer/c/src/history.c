#include "app.h"

void history_init(History *history) {
    history->count = 0;
    history->limit = MAX_HISTORY;
}

void history_push(History *history, const Store *store) {
    if (history->count >= history->limit) {
        free(history->items[0]);
        int index = 1;
        while (index < history->count) {
            history->items[index - 1] = history->items[index];
            index += 1;
        }
        history->count -= 1;
    }
    Store *copy = store_clone(store);
    if (copy == NULL) {
        return;
    }
    history->items[history->count] = copy;
    history->count += 1;
}

void history_drop_last(History *history) {
    if (history->count > 0) {
        history->count -= 1;
        free(history->items[history->count]);
    }
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return -1;
    }
    history->count -= 1;
    Store *snapshot = history->items[history->count];
    store_restore(store, snapshot);
    free(snapshot);
    return history->count;
}

void history_free(History *history) {
    int index = 0;
    while (index < history->count) {
        free(history->items[index]);
        index += 1;
    }
    history->count = 0;
}
