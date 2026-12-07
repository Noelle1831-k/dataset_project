#include "app.h"

int history_push(History *history, const char *action, const ClassRec *rec, int has_snapshot) {
    if (history->count >= MAX_HISTORY) { return 0; }
    HistoryEntry *entry = &history->entries[history->count];
    strcpy(entry->action, action);
    strcpy(entry->id, rec->id);
    entry->snapshot = *rec;
    entry->has_snapshot = has_snapshot;
    history->count += 1;
    return 1;
}

int history_pop(History *history, HistoryEntry *out) {
    if (history->count == 0) { return 0; }
    history->count -= 1;
    *out = history->entries[history->count];
    return 1;
}

void handle_undo(Store *store, History *history, char *out, int cap) {
    HistoryEntry entry;
    if (!history_pop(history, &entry)) {
        snprintf(out, (size_t)cap, "ERR EMPTY_HISTORY");
        return;
    }
    if (strcmp(entry.action, "ADD") == 0) {
        store_remove(store, entry.id);
    } else {
        store_put(store, &entry.snapshot);
    }
    snprintf(out, (size_t)cap, "OK UNDO %s %s", entry.action, entry.id);
}
