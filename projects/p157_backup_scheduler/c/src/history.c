#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    for (int i = 0; i < history->count; i += 1) {
        store_free(&history->items[i]);
    }
    free(history->items);
    history->items = NULL;
    history->count = 0;
    history->capacity = 0;
}

static int history_reserve(History *history, int needed) {
    Store *grown;
    int capacity;
    if (needed <= history->capacity) {
        return 1;
    }
    capacity = history->capacity == 0 ? 8 : history->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (Store *)realloc(history->items, (size_t)capacity * sizeof(Store));
    if (grown == NULL) {
        return 0;
    }
    history->items = grown;
    history->capacity = capacity;
    return 1;
}

void history_record(History *history, const Store *store) {
    if (history->count >= 200) {
        store_free(&history->items[0]);
        memmove(&history->items[0], &history->items[1],
                (size_t)(history->count - 1) * sizeof(Store));
        history->count -= 1;
    }
    if (!history_reserve(history, history->count + 1)) {
        return;
    }
    store_clone(&history->items[history->count], store);
    history->count += 1;
}

int history_undo(History *history, Store *store) {
    int last;
    if (history->count == 0) {
        return 0;
    }
    last = history->count - 1;
    store_free(store);
    *store = history->items[last];
    history->items[last].jobs = NULL;
    history->items[last].count = 0;
    history->items[last].capacity = 0;
    history->count = last;
    return 1;
}

int history_depth(const History *history) {
    return history->count;
}
