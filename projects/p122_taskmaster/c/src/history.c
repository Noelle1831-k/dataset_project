#include "app.h"

void history_init(History *history) {
    history->head = 0;
    history->count = 0;
}

int history_size(const History *history) {
    return history->count;
}

void history_record(History *history, const Task *snapshot, int count) {
    int index = 0;
    int slot = history->head;
    while (index < count) {
        history->frames[slot][index] = snapshot[index];
        index += 1;
    }
    history->sizes[slot] = count;
    history->head = (history->head + 1) % MAX_HISTORY;
    if (history->count < MAX_HISTORY) {
        history->count += 1;
    }
}

bool history_undo(History *history, Store *store) {
    int slot;
    if (history->count == 0) {
        return false;
    }
    slot = (history->head + MAX_HISTORY - 1) % MAX_HISTORY;
    store_restore(store, history->frames[slot], history->sizes[slot]);
    history->head = slot;
    history->count -= 1;
    return true;
}
