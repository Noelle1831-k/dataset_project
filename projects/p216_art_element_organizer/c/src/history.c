#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    for (int index = 0; index < history->count; index += 1) {
        snapshot_free(&history->items[index]);
    }
    free(history->items);
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

int history_push(History *history, Snapshot snapshot) {
    if (history->count >= MAX_HISTORY) {
        snapshot_free(&history->items[0]);
        for (int index = 0; index + 1 < history->count; index += 1) {
            history->items[index] = history->items[index + 1];
        }
        history->count -= 1;
    }
    if (history->count >= history->capacity) {
        int next_capacity = history->capacity == 0 ? 8 : history->capacity * 2;
        Snapshot *next = realloc(history->items,
                                 (size_t)next_capacity * sizeof(Snapshot));
        if (next == NULL) {
            snapshot_free(&snapshot);
            return history->count;
        }
        history->items = next;
        history->capacity = next_capacity;
    }
    history->items[history->count] = snapshot;
    history->count += 1;
    return history->count;
}

int history_can_undo(const History *history) {
    return history->count > 0;
}

Result history_undo(Store *store, History *history) {
    Result result;
    if (!history_can_undo(history)) {
        result.ok = 0;
        strcpy(result.message, "ERR NO_UNDO");
        return result;
    }
    Snapshot snapshot = history->items[history->count - 1];
    history->count -= 1;
    store_restore(store, &snapshot);
    snapshot_free(&snapshot);
    result.ok = 1;
    snprintf(result.message, sizeof(result.message), "OK UNDO %d",
             store_count(store));
    return result;
}
