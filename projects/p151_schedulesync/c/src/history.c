#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, const char *action, long long ident,
                    const Task *before) {
    if (history->count >= HISTORY_CAP) {
        task_free(history->entries[0].before);
        for (int index = 1; index < history->count; index += 1) {
            history->entries[index - 1] = history->entries[index];
        }
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    strncpy(entry->action, action, 7);
    entry->action[7] = '\0';
    entry->ident = ident;
    entry->has_before = before != NULL;
    entry->before = before != NULL ? task_clone(before) : NULL;
    history->count += 1;
}

bool history_undo(History *history, Store *store, char *action, size_t cap,
                  long long *ident) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    HistoryEntry entry = history->entries[history->count];
    strncpy(action, entry.action, cap - 1);
    action[cap - 1] = '\0';
    *ident = entry.ident;
    if (strcmp(entry.action, "ADD") == 0) {
        store_remove(store, entry.ident);
    } else if (strcmp(entry.action, "UPDATE") == 0 && entry.has_before) {
        Task *copy = task_clone(entry.before);
        if (copy != NULL) {
            store_replace(store, copy);
        }
    } else if (strcmp(entry.action, "DEL") == 0 && entry.has_before) {
        Task *copy = task_clone(entry.before);
        if (copy != NULL) {
            store_insert(store, copy);
        }
    }
    task_free(entry.before);
    return true;
}
