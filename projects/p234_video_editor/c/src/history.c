#include "app.h"

void history_init(History *history) {
    history->head = 0;
    history->count = 0;
}

void history_record(History *history, const Store *store, const char *action) {
    int slot;
    if (history->count < MAX_HISTORY) {
        slot = (history->head + history->count) % MAX_HISTORY;
        history->count += 1;
    } else {
        slot = history->head;
        history->head = (history->head + 1) % MAX_HISTORY;
    }
    Snapshot *snapshot = &history->items[slot];
    snprintf(snapshot->action, sizeof(snapshot->action), "%s", action);
    snapshot->state = *store;
}

bool history_discard(History *history) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    return true;
}

bool history_undo(History *history, Store *store, char *action_out) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    int slot = (history->head + history->count) % MAX_HISTORY;
    Snapshot *snapshot = &history->items[slot];
    snprintf(action_out, 16, "%s", snapshot->action);
    *store = snapshot->state;
    return true;
}

const char *history_last_action(const History *history) {
    if (history->count == 0) {
        return "-";
    }
    int slot = (history->head + history->count - 1) % MAX_HISTORY;
    return history->items[slot].action;
}
