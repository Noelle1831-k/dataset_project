#include "app.h"

void history_record(History *history, const Store *current) {
    int slot = 0;
    if (history->count >= MAX_HISTORY) {
        slot = history->head;
        history->head = (history->head + 1) % MAX_HISTORY;
    } else {
        slot = (history->head + history->count) % MAX_HISTORY;
        history->count += 1;
    }
    history->states[slot] = *current;
}

bool history_undo(History *history, Store *current) {
    if (history->count <= 0) {
        return false;
    }
    int last = (history->head + history->count - 1) % MAX_HISTORY;
    *current = history->states[last];
    history->count -= 1;
    return true;
}
