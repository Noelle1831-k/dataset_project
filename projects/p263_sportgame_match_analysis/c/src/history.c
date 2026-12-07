#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    free(history->items);
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

bool history_push(History *history, const HistoryEntry *entry) {
    if (history->count == history->capacity) {
        size_t next = history->capacity == 0 ? 8 : history->capacity * 2;
        HistoryEntry *grown = realloc(history->items, next * sizeof(HistoryEntry));
        if (grown == NULL) {
            return false;
        }
        history->items = grown;
        history->capacity = next;
    }
    history->items[history->count] = *entry;
    history->count += 1;
    return true;
}

bool history_pop(History *history, HistoryEntry *out) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    *out = history->items[history->count];
    return true;
}

size_t history_size(const History *history) {
    return history->count;
}
