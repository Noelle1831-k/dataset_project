#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_clear(History *history) {
    history->count = 0;
}

void history_record(History *history, const char *action, const Quest *before, const char *qid) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    strcpy(entry->action, action);
    strcpy(entry->qid, qid);
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    }
    history->count += 1;
}

int history_undo(History *history, Store *store, char *action, char *qid) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    HistoryEntry entry = history->entries[history->count];
    strcpy(action, entry.action);
    strcpy(qid, entry.qid);
    if (strcmp(entry.action, "ADD") == 0) {
        store_remove(store, entry.qid);
        return 1;
    }
    if (strcmp(entry.action, "UPDATE") == 0 ||
        strcmp(entry.action, "DELETE") == 0) {
        store_add(store, &entry.before);
        return 1;
    }
    return 0;
}
