#include "app.h"

bool history_init(History *history, size_t limit) {
    history->capacity = 8;
    history->count = 0;
    history->limit = limit;
    history->entries = (HistoryEntry *)malloc(history->capacity * sizeof(HistoryEntry));
    return history->entries != NULL;
}

void history_free(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_record(History *history, const char *operation, const Product *snapshot) {
    if (history->count >= history->limit) {
        memmove(&history->entries[0], &history->entries[1],
                (history->count - 1) * sizeof(HistoryEntry));
        history->count -= 1;
    }
    if (history->count >= history->capacity) {
        size_t next_capacity = history->capacity * 2;
        HistoryEntry *next = (HistoryEntry *)realloc(history->entries,
                                                    next_capacity * sizeof(HistoryEntry));
        if (next == NULL) {
            return;
        }
        history->entries = next;
        history->capacity = next_capacity;
    }
    HistoryEntry *entry = &history->entries[history->count];
    snprintf(entry->operation, sizeof(entry->operation), "%s", operation);
    entry->snapshot = *snapshot;
    history->count += 1;
}

bool history_undo(History *history, Store *store, char *operation, size_t operation_size,
                  char *pid, size_t pid_size) {
    if (history->count == 0) {
        return false;
    }
    HistoryEntry entry = history->entries[history->count - 1];
    history->count -= 1;
    snprintf(operation, operation_size, "%s", entry.operation);
    snprintf(pid, pid_size, "%s", entry.snapshot.pid);
    if (strcmp(entry.operation, "ADD") == 0) {
        Product removed;
        store_remove(store, entry.snapshot.pid, &removed);
    } else if (strcmp(entry.operation, "UPDATE") == 0 ||
               strcmp(entry.operation, "DELETE") == 0) {
        store_replace(store, &entry.snapshot);
    } else {
        return false;
    }
    return true;
}

void perform_undo(Store *store, History *history, FILE *out) {
    char operation[8];
    char pid[MAX_ID_LEN + 1];
    if (!history_undo(history, store, operation, sizeof(operation), pid, sizeof(pid))) {
        fprintf(out, "ERR EMPTY\n");
        return;
    }
    fprintf(out, "OK UNDO %s %s\n", operation, pid);
}
