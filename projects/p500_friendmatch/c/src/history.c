#include "app.h"

void history_init(History *history) {
    history->limit = MAX_HISTORY;
    history->count = 0;
    history->head = 0;
}

void history_record(History *history, const char *action, const Store *store) {
    int index;
    if (history->count < history->limit) {
        index = (history->head + history->count) % history->limit;
        history->count += 1;
    } else {
        index = history->head;
        history->head = (history->head + 1) % history->limit;
    }
    snprintf(history->entries[index].action, sizeof(history->entries[index].action),
             "%s", action);
    store_snapshot(store, &history->entries[index].snapshot);
}

int history_undo(History *history, Store *store, char *action, size_t action_size) {
    if (history->count == 0) {
        return 0;
    }
    int index = (history->head + history->count - 1) % history->limit;
    HistoryEntry *entry = &history->entries[index];
    snprintf(action, action_size, "%s", entry->action);
    store_restore(store, &entry->snapshot);
    history->count -= 1;
    return 1;
}

int history_depth(const History *history) {
    return history->count;
}
