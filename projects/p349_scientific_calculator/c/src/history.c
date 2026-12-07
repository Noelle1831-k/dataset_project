#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

static void push_entry(History *history, int kind, const char *name, int old_exists, long long old_value) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = kind;
    snprintf(entry->name, sizeof(entry->name), "%s", name);
    entry->old_exists = old_exists;
    entry->old_value = old_value;
    history->count += 1;
}

void history_record_set(History *history, const Store *store, const char *name) {
    long long value = 0;
    int exists = store_get(store, name, &value);
    push_entry(history, 1, name, exists, value);
}

void history_record_delete(History *history, const Store *store, const char *name) {
    long long value = 0;
    store_get(store, name, &value);
    push_entry(history, 2, name, 1, value);
}

int history_depth(const History *history) {
    return history->count;
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    HistoryEntry action = history->entries[history->count];
    if (action.old_exists) {
        if (!store_contains(store, action.name) && store_size(store) >= MAX_VARS) {
            return 0;
        }
        store_set(store, action.name, action.old_value);
    } else {
        store_delete(store, action.name);
    }
    return 1;
}
