#include "app.h"

void history_push(History *history, const Store *store) {
    if (history->count >= history->limit) {
        for (int i = 0; i + 1 < history->count; ++i) {
            history->items[i] = history->items[i + 1];
        }
        history->count -= 1;
    }
    clone_store(&history->items[history->count], store);
    history->count += 1;
}

void history_discard(History *history) {
    if (history->count > 0) {
        history->count -= 1;
    }
}

void history_undo(History *history, Store *store, char *out, size_t cap) {
    if (history->count == 0) {
        snprintf(out, cap, "ERR EMPTY_HISTORY");
        return;
    }
    history->count -= 1;
    clone_store(store, &history->items[history->count]);
    snprintf(out, cap, "OK UNDO");
}
