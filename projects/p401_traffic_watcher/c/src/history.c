#include "app.h"

void history_init(History *history) {
    history->start = 0;
    history->len = 0;
}

int history_depth(const History *history) {
    return history->len;
}

void history_record(History *history, const Store *store, const char *action) {
    if (history->len == MAX_HISTORY) {
        history->start = (history->start + 1) % MAX_HISTORY;
        history->len -= 1;
    }
    int index = (history->start + history->len) % MAX_HISTORY;
    HistoryEntry *entry = &history->entries[index];
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    entry->state = *store;
    history->len += 1;
}

int history_undo(History *history, Store *store, char *action) {
    if (history->len == 0) {
        return 0;
    }
    int index = (history->start + history->len - 1) % MAX_HISTORY;
    HistoryEntry *entry = &history->entries[index];
    *store = entry->state;
    snprintf(action, sizeof(entry->action), "%s", entry->action);
    history->len -= 1;
    return 1;
}
