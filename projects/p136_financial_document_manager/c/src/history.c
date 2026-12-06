#include "app.h"

void history_init(History *history) {
    history->capacity = 8;
    history->count = 0;
    history->entries = (HistoryEntry *)malloc((size_t)history->capacity * sizeof(HistoryEntry));
}

void history_free(History *history) {
    int index = 0;
    while (index < history->count) {
        snapshot_free(&history->entries[index].snapshot);
        index += 1;
    }
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_record(History *history, const Store *store, const char *label, const char *doc_id) {
    if (history->count >= HISTORY_LIMIT) {
        snapshot_free(&history->entries[0].snapshot);
        if (history->count > 1) {
            memmove(&history->entries[0], &history->entries[1],
                    (size_t)(history->count - 1) * sizeof(HistoryEntry));
        }
        history->count -= 1;
    }
    if (history->count >= history->capacity) {
        int next_capacity = history->capacity * 2 + 1;
        HistoryEntry *next = (HistoryEntry *)realloc(history->entries,
                                                     (size_t)next_capacity * sizeof(HistoryEntry));
        if (next == NULL) {
            return;
        }
        history->entries = next;
        history->capacity = next_capacity;
    }
    HistoryEntry *entry = &history->entries[history->count];
    if (!store_snapshot(store, &entry->snapshot)) {
        return;
    }
    strcpy(entry->label, label);
    strcpy(entry->doc_id, doc_id);
    history->count += 1;
}

const char *history_undo(History *history, Store *store, char *out, size_t cap) {
    HistoryEntry *entry = NULL;
    if (history->count == 0) {
        return "ERR EMPTY";
    }
    entry = &history->entries[history->count - 1];
    store_restore(store, &entry->snapshot);
    snprintf(out, cap, "OK UNDO %s %s", entry->label, entry->doc_id);
    snapshot_free(&entry->snapshot);
    history->count -= 1;
    return NULL;
}
