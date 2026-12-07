#include "app.h"

void record_history(Store *store, const char *kind, const Block *old_block) {
    if (store->hist_count >= MAX_HISTORY) {
        memmove(&store->history[0], &store->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(HistoryEntry));
        store->hist_count = MAX_HISTORY - 1;
    }
    HistoryEntry *entry = &store->history[store->hist_count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    clone_block(&entry->old, old_block);
    store->hist_count += 1;
}

int undo(Store *store, char *message, size_t capacity) {
    if (store->hist_count == 0) {
        return 0;
    }
    store->hist_count -= 1;
    HistoryEntry entry = store->history[store->hist_count];
    if (strcmp(entry.kind, "ADD") == 0) {
        remove_block(store, entry.old.id);
    } else if (strcmp(entry.kind, "UPDATE") == 0) {
        replace_block(store, &entry.old);
    } else if (strcmp(entry.kind, "DELETE") == 0) {
        insert_block(store, &entry.old);
    }
    snprintf(message, capacity, "OK UNDO %s %d", entry.kind, entry.old.id);
    return 1;
}
