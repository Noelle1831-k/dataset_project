#include "app.h"

void history_init(History *journal) {
    journal->depth = 0;
    journal->head = 0;
    journal->dropped = 0;
}

int history_push(History *journal, const HistoryEntry *entry) {
    journal->entries[journal->head] = *entry;
    journal->head = (journal->head + 1) % MAX_HISTORY;
    if (journal->depth < MAX_HISTORY) {
        journal->depth += 1;
    } else {
        journal->dropped += 1;
    }
    return 1;
}

int history_pop(History *journal, HistoryEntry *out) {
    if (journal->depth == 0) {
        return 0;
    }
    journal->head = (journal->head + MAX_HISTORY - 1) % MAX_HISTORY;
    journal->depth -= 1;
    *out = journal->entries[journal->head];
    return 1;
}

int history_restore(const HistoryEntry *entry, Store *store) {
    Item *target = NULL;
    int i = 0;
    int restored = 0;
    if (strcmp(entry->kind, "ADD") == 0) {
        return store_drop(store, entry->id);
    }
    if (strcmp(entry->kind, "UPDATE") == 0) {
        target = store_get(store, entry->item.id);
        if (target == NULL) {
            return 0;
        }
        target->qty = entry->item.qty;
        target->value = entry->item.value;
        target->expires = entry->item.expires;
        store->revision += 1;
        return 1;
    }
    if (strcmp(entry->kind, "REMOVE") == 0) {
        return store_put(store, &entry->item);
    }
    if (strcmp(entry->kind, "TICK") == 0) {
        for (i = 0; i < entry->touched_count; i += 1) {
            target = store_get(store, entry->touched_ids[i]);
            if (target == NULL) {
                continue;
            }
            target->expires = entry->touched_expires[i];
            restored = 1;
        }
        if (restored) {
            store->revision += 1;
        }
    }
    return 0;
}

int history_undo(History *journal, Store *store, char *kind, int kind_len, int *err) {
    HistoryEntry entry;
    *err = ERR_NONE;
    if (!history_pop(journal, &entry)) {
        *err = ERR_EMPTY_HISTORY;
        return 0;
    }
    history_restore(&entry, store);
    snprintf(kind, (size_t)kind_len, "%s", entry.kind);
    return 1;
}
