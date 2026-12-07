#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_clear(History *history) {
    int index;
    for (index = 0; index < history->count; ++index) {
        free(history->items[index].items);
    }
    history->count = 0;
}

void history_free(History *history) {
    history_clear(history);
    free(history->items);
    history->items = NULL;
    history->capacity = 0;
}

static int history_reserve(History *history, int needed) {
    int next;
    Snapshot *grown;
    if (needed <= history->capacity) {
        return 1;
    }
    next = history->capacity > 0 ? history->capacity * 2 : 8;
    while (next < needed) {
        next = next * 2;
    }
    grown = (Snapshot *)realloc(history->items, (size_t)next * sizeof(Snapshot));
    if (grown == NULL) {
        return 0;
    }
    history->items = grown;
    history->capacity = next;
    return 1;
}

int history_record(History *history, const Store *store) {
    Snapshot snapshot;
    if (!store_snapshot(store, &snapshot)) {
        return 0;
    }
    if (!history_reserve(history, history->count + 1)) {
        free(snapshot.items);
        return 0;
    }
    history->items[history->count] = snapshot;
    history->count += 1;
    if (history->count > 2000) {
        free(history->items[0].items);
        memmove(&history->items[0], &history->items[1],
                (size_t)(history->count - 1) * sizeof(Snapshot));
        history->count -= 1;
    }
    return 1;
}

int history_undo(History *history, Snapshot *out) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    out->items = history->items[history->count].items;
    out->count = history->items[history->count].count;
    return 1;
}
