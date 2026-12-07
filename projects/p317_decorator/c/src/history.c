#include "app.h"

void history_init(History *history, int limit) {
    history->items = NULL;
    history->depth = 0;
    history->capacity = 0;
    history->limit = limit;
}

void history_free(History *history) {
    for (int i = 0; i < history->depth; ++i) {
        snapshot_free(&history->items[i]);
    }
    free(history->items);
    history->items = NULL;
    history->depth = 0;
    history->capacity = 0;
}

static void history_grow(History *history) {
    if (history->depth < history->capacity) {
        return;
    }
    int capacity = history->capacity == 0 ? 8 : history->capacity * 2;
    Snapshot *grown = (Snapshot *)realloc(history->items, (size_t)capacity * sizeof(Snapshot));
    if (grown == NULL) {
        return;
    }
    history->items = grown;
    history->capacity = capacity;
}

void history_remember(History *history, const Store *store) {
    if (history->limit > 0 && history->depth >= history->limit) {
        snapshot_free(&history->items[0]);
        for (int i = 0; i + 1 < history->depth; ++i) {
            history->items[i] = history->items[i + 1];
        }
        history->depth -= 1;
    }
    history_grow(history);
    if (history->depth >= history->capacity) {
        return;
    }
    history->items[history->depth] = store_snapshot(store);
    history->depth += 1;
}

int history_depth(const History *history) {
    return history->depth;
}

bool history_undo(History *history, Store *store, int count) {
    if (count < 1 || count > history->depth) {
        return false;
    }
    int target = history->depth - count;
    store_restore(store, &history->items[target]);
    for (int i = target; i < history->depth; ++i) {
        snapshot_free(&history->items[i]);
    }
    history->depth = target;
    return true;
}
