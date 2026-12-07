#include "app.h"

void history_init(History *history) {
    history->head = 0;
    history->len = 0;
}

void history_record(History *history, const Store *store) {
    int slot = 0;
    if (history->len >= CAP_HISTORY) {
        history->head = (history->head + 1) % CAP_HISTORY;
        history->len -= 1;
    }
    slot = (history->head + history->len) % CAP_HISTORY;
    store_restore(&history->frames[slot], store);
    history->len += 1;
}

int history_can_undo(const History *history) {
    return history->len > 0;
}

int history_undo(History *history, Store *store) {
    int slot = 0;
    if (history->len <= 0) {
        return 0;
    }
    slot = (history->head + history->len - 1) % CAP_HISTORY;
    store_restore(store, &history->frames[slot]);
    history->len -= 1;
    return 1;
}

int history_depth(const History *history) {
    return history->len;
}
