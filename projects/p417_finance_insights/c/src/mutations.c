#include "app.h"

const char *add_transaction(LedgerStore *store, ActionHistory *history, const Tx *item) {
    if (!store_insert(store, item)) {
        return "DUP_ID";
    }
    history_record_add(history, item->id);
    return "OK";
}

const char *update_transaction(LedgerStore *store, ActionHistory *history, const Tx *item) {
    int index = store_find(store, item->id);
    Tx before;
    if (index < 0) {
        return "NOT_FOUND";
    }
    before = store->items[index];
    if (!store_replace(store, item)) {
        return "NOT_FOUND";
    }
    history_record_change(history, "UPDATE", &before);
    return "OK";
}

const char *delete_transaction(LedgerStore *store, ActionHistory *history, int ident) {
    Tx before;
    if (!store_remove(store, ident, &before)) {
        return "NOT_FOUND";
    }
    history_record_change(history, "DEL", &before);
    return "OK";
}

bool apply_undo(LedgerStore *store, ActionHistory *history, ActionEntry *entry) {
    Tx discarded;
    if (!history_undo(history, entry)) {
        return false;
    }
    if (strcmp(entry->kind, "ADD") == 0) {
        store_remove(store, entry->id, &discarded);
    } else if (strcmp(entry->kind, "UPDATE") == 0 || strcmp(entry->kind, "DEL") == 0) {
        if (entry->has_before) {
            store_restore(store, &entry->before);
        }
    }
    return true;
}
