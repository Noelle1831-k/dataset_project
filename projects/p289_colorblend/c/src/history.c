#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push(History *history, const Store *store) {
    if (history->count >= MAX_HISTORY) {
        for (int index = 1; index < MAX_HISTORY; index++) {
            history->frames[index - 1] = history->frames[index];
        }
        history->count = MAX_HISTORY - 1;
    }
    store_copy(store, &history->frames[history->count]);
    history->count++;
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return -1;
    }
    history->count--;
    store_copy(&history->frames[history->count], store);
    return history->count;
}

int history_depth(const History *history) {
    return history->count;
}

const char *undo_last(Store *store, History *history,
                      char *output, size_t capacity) {
    int remaining = history_undo(history, store);
    if (remaining < 0) {
        return "EMPTY";
    }
    snprintf(output, capacity, "OK UNDO %d", remaining);
    return NULL;
}
