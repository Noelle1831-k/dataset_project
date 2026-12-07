#include "app.h"

void history_init(History *history) {
    history->snapshots = NULL;
    history->len = 0;
    history->cap = 0;
}

void history_free(History *history) {
    size_t index = 0;
    while (index < history->len) {
        free(history->snapshots[index].items);
        index += 1;
    }
    free(history->snapshots);
    history->snapshots = NULL;
    history->len = 0;
    history->cap = 0;
}

static bool history_reserve(History *history, size_t needed) {
    if (history->cap >= needed) {
        return true;
    }
    size_t next = history->cap == 0 ? 8 : history->cap * 2;
    while (next < needed) {
        next *= 2;
    }
    RecordVec *items = realloc(history->snapshots, next * sizeof(RecordVec));
    if (items == NULL) {
        return false;
    }
    history->snapshots = items;
    history->cap = next;
    return true;
}

void history_record(History *history, const Store *store) {
    if (!history_reserve(history, history->len + 1)) {
        return;
    }
    RecordVec *snapshot = &history->snapshots[history->len];
    store_snapshot(store, snapshot);
    history->len += 1;
}

bool history_can_undo(const History *history) {
    return history->len > 0;
}

bool history_undo(History *history, Store *store) {
    if (!history_can_undo(history)) {
        return false;
    }
    RecordVec *snapshot = &history->snapshots[history->len - 1];
    store_restore(store, snapshot);
    free(snapshot->items);
    snapshot->items = NULL;
    snapshot->len = 0;
    snapshot->cap = 0;
    history->len -= 1;
    return true;
}
