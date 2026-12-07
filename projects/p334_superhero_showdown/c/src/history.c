#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->depth = 0;
    history->capacity = 0;
}

void history_clear(History *history) {
    history->depth = 0;
}

int history_depth(const History *history) {
    return history->depth;
}

void history_record(History *history, const Store *store) {
    if (history->depth >= MAX_HISTORY) {
        memmove(&history->items[0], &history->items[1],
                sizeof(Snapshot) * (size_t)(MAX_HISTORY - 1));
        history->depth = MAX_HISTORY - 1;
    }
    if (history->depth >= history->capacity) {
        int next = history->capacity == 0 ? 64 : history->capacity * 2;
        if (next > MAX_HISTORY) {
            next = MAX_HISTORY;
        }
        Snapshot *grown = realloc(history->items, sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        history->items = grown;
        history->capacity = next;
    }
    store_snapshot(store, &history->items[history->depth]);
    history->depth += 1;
}

int history_undo(History *history, Store *store, int steps) {
    int wanted = steps < history->depth ? steps : history->depth;
    if (wanted <= 0) {
        return 0;
    }
    int target = history->depth - wanted;
    store_restore(store, &history->items[target]);
    history->depth = target;
    return wanted;
}

void history_free(History *history) {
    free(history->items);
    history->items = NULL;
    history->depth = 0;
    history->capacity = 0;
}
