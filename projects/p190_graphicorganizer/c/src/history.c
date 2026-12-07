#include "app.h"

static void append_entry(History *history, const HistoryEntry *entry) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->entries[0], &history->entries[1],
                sizeof(HistoryEntry) * (size_t)(MAX_HISTORY - 1));
        history->count = MAX_HISTORY - 1;
    }
    history->entries[history->count] = *entry;
    history->count += 1;
}

void history_record_add(History *history, const char *ident) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    copy_text(entry.op, 8, "ADD");
    copy_text(entry.id, ID_CAP, ident);
    entry.has_before = 0;
    append_entry(history, &entry);
}

void history_record_update(History *history, const Item *item) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    copy_text(entry.op, 8, "UPDATE");
    copy_text(entry.id, ID_CAP, item->id);
    entry.before = *item;
    entry.has_before = 1;
    append_entry(history, &entry);
}

void history_record_delete(History *history, const Item *item) {
    HistoryEntry entry;
    memset(&entry, 0, sizeof(HistoryEntry));
    copy_text(entry.op, 8, "DELETE");
    copy_text(entry.id, ID_CAP, item->id);
    entry.before = *item;
    entry.has_before = 1;
    append_entry(history, &entry);
}

int history_empty(const History *history) {
    return history->count == 0;
}

const char *history_undo(Store *store, History *history, char *op, char *ident) {
    if (history->count <= 0) {
        return "UNDO_EMPTY";
    }
    history->count -= 1;
    HistoryEntry *entry = &history->entries[history->count];
    copy_text(op, 8, entry->op);
    copy_text(ident, ID_CAP, entry->id);
    if (strcmp(entry->op, "ADD") == 0) {
        store_remove(store, entry->id);
    } else {
        store_put(store, &entry->before);
    }
    return NULL;
}
