#include "app.h"

void app_history_init(History *history, int limit) {
    history->limit = limit;
    history->count = 0;
    history->entries = (HistoryEntry *)malloc(sizeof(HistoryEntry) * (size_t)limit);
    if (history->entries == NULL) {
        history->limit = 0;
    }
}

void app_history_free(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->limit = 0;
}

void app_history_record(History *history, const char *action, const char *file_id, const CodeFile *before) {
    if (history->limit <= 0 || history->entries == NULL) {
        return;
    }
    if (history->count >= history->limit) {
        for (int index = 1; index < history->count; index += 1) {
            history->entries[index - 1] = history->entries[index];
        }
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    snprintf(entry->action, sizeof(entry->action), "%s", action);
    snprintf(entry->file_id, sizeof(entry->file_id), "%s", file_id);
    entry->has_before = before != NULL;
    if (before != NULL) {
        app_code_copy(&entry->before, before);
    }
    history->count += 1;
}

bool app_history_pop(History *history, HistoryEntry *entry) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    *entry = history->entries[history->count];
    return true;
}

void app_undo(Store *store, History *history, char *result) {
    HistoryEntry entry;
    if (!app_history_pop(history, &entry)) {
        snprintf(result, APP_LINE_MAX, "ERR EMPTY");
        return;
    }
    if (strcmp(entry.action, "add") == 0) {
        if (!app_store_remove(store, entry.file_id)) {
            snprintf(result, APP_LINE_MAX, "ERR NOTFOUND");
            return;
        }
    } else if (!entry.has_before || !app_store_restore(store, &entry.before)) {
        snprintf(result, APP_LINE_MAX, "ERR CAP");
        return;
    }
    snprintf(result, APP_LINE_MAX, "OK UNDO %s", entry.file_id);
}
