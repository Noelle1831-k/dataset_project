#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record_create(History *history, const char *ident) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    JournalEntry *entry = &history->entries[history->count];
    entry->created = true;
    strncpy(entry->ident, ident, sizeof(entry->ident) - 1);
    entry->ident[sizeof(entry->ident) - 1] = '\0';
    history->count += 1;
}

void history_record_change(History *history, const Threat *threat) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    JournalEntry *entry = &history->entries[history->count];
    entry->created = false;
    strncpy(entry->ident, threat->ident, sizeof(entry->ident) - 1);
    entry->ident[sizeof(entry->ident) - 1] = '\0';
    entry->before = *threat;
    history->count += 1;
}

bool history_can_undo(const History *history, int count) {
    if (count < 1) {
        return false;
    }
    return history->count >= count;
}

bool history_undo(History *history, Store *store, int count) {
    if (!history_can_undo(history, count)) {
        return false;
    }
    for (int step = 0; step < count; step += 1) {
        JournalEntry entry = history->entries[history->count - 1];
        history->count -= 1;
        if (entry.created) {
            store_drop(store, entry.ident);
        } else {
            store_restore(store, &entry.before);
        }
    }
    return true;
}
