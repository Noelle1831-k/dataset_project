#include "app.h"

void history_init(History *hist) {
    hist->capacity = 16;
    hist->count = 0;
    hist->entries = (HistoryEntry *)malloc(sizeof(HistoryEntry) * 16);
    if (hist->entries == NULL) {
        hist->capacity = 0;
    }
}

static int history_grow(History *hist) {
    int next = hist->capacity == 0 ? 8 : hist->capacity * 2;
    HistoryEntry *grown = (HistoryEntry *)realloc(hist->entries, sizeof(HistoryEntry) * next);
    if (grown == NULL) {
        return 0;
    }
    hist->entries = grown;
    hist->capacity = next;
    return 1;
}

int history_record(History *hist, const HistoryEntry *entry) {
    if (hist->count >= hist->capacity) {
        if (!history_grow(hist)) {
            return 0;
        }
    }
    hist->entries[hist->count] = *entry;
    hist->count += 1;
    return 1;
}

int history_undo(Store *store, History *hist, char *pid_out) {
    if (hist->count == 0) {
        return 0;
    }
    HistoryEntry entry = hist->entries[hist->count - 1];
    hist->count -= 1;
    if (strcmp(entry.kind, "ADD") == 0) {
        Point removed;
        if (!store_remove(store, entry.id, &removed)) {
            history_record(hist, &entry);
            return 0;
        }
        strcpy(pid_out, entry.id);
        return 1;
    }
    if (strcmp(entry.kind, "UPD") == 0) {
        long long previous = 0;
        if (!store_overwrite(store, entry.id, entry.old_value, &previous)) {
            history_record(hist, &entry);
            return 0;
        }
        strcpy(pid_out, entry.id);
        return 1;
    }
    if (strcmp(entry.kind, "DEL") == 0) {
        if (!store_insert(store, entry.id, entry.metric, entry.value)) {
            history_record(hist, &entry);
            return 0;
        }
        strcpy(pid_out, entry.id);
        return 1;
    }
    history_record(hist, &entry);
    return 0;
}

void history_free(History *hist) {
    free(hist->entries);
    hist->entries = NULL;
    hist->count = 0;
    hist->capacity = 0;
}
