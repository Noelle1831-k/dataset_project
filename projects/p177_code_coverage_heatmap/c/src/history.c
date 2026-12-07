#include "app.h"

void push_entry(Journal *journal, const char *kind, const char *file_id, const Record *prev) {
    if (journal->count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < journal->count; ++i) {
            journal->items[i] = journal->items[i + 1];
        }
        journal->count -= 1;
    }
    HistoryEntry *entry = &journal->items[journal->count];
    memset(entry, 0, sizeof(HistoryEntry));
    strcpy(entry->kind, kind);
    strcpy(entry->file_id, file_id);
    entry->has_prev = 0;
    if (prev != NULL) {
        entry->has_prev = 1;
        entry->prev = *prev;
    }
    journal->count += 1;
}

int undo_last(Store *store, Journal *journal, long long n) {
    int applied = 0;
    while (applied < n && journal->count > 0) {
        HistoryEntry entry = journal->items[journal->count - 1];
        journal->count -= 1;
        if (strcmp(entry.kind, "ADD") == 0) {
            Record removed;
            store_remove(store, entry.file_id, &removed);
        } else if (strcmp(entry.kind, "UPD") == 0) {
            Record *rec = store_find(store, entry.file_id);
            if (rec != NULL && entry.has_prev) {
                rec->covered = entry.prev.covered;
            }
        } else {
            if (entry.has_prev) {
                store_insert(store, &entry.prev);
            }
        }
        applied += 1;
    }
    return applied;
}
