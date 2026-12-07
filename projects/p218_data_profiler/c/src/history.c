#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, ActionKind kind, const Record *snapshot) {
    if (history->count >= MAX_HISTORY) {
        int moving = history->count - 1;
        memmove(&history->entries[0], &history->entries[1],
            (size_t)moving * sizeof(HistoryEntry));
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = kind;
    entry->snapshot = *snapshot;
    history->count += 1;
}

bool history_undo(History *history, Store *store, HistoryEntry *entry) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    *entry = history->entries[history->count];
    Record ignored;
    if (entry->kind == ACTION_CREATE) {
        store_remove(store, entry->snapshot.id, &ignored);
    } else if (entry->kind == ACTION_DELETE) {
        store_insert(store, &entry->snapshot);
    } else {
        store_replace(store, &entry->snapshot);
    }
    return true;
}

const char *apply_undo(Store *store, History *history, char *msg) {
    HistoryEntry entry;
    if (!history_undo(history, store, &entry)) {
        return "ERR NO_UNDO";
    }
    const char *kind = "UPDATE";
    if (entry.kind == ACTION_CREATE) {
        kind = "CREATE";
    } else if (entry.kind == ACTION_DELETE) {
        kind = "DELETE";
    }
    snprintf(msg, 64, "OK UNDO %s %d", kind, entry.snapshot.id);
    return msg;
}
