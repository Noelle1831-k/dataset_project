#include "app.h"

void history_init(History *history) {
    history->count = 0;
    int pos = 0;
    while (pos < HISTORY_CAP) {
        history->entries[pos].command[0] = '\0';
        store_init(&history->entries[pos].state);
        pos += 1;
    }
}

void history_free(History *history) {
    int pos = 0;
    while (pos < history->count) {
        store_free(&history->entries[pos].state);
        pos += 1;
    }
    history->count = 0;
}

void history_record(History *history, const char *command, Store *store) {
    if (history->count >= HISTORY_CAP) {
        store_free(&history->entries[0].state);
        int pos = 0;
        while (pos + 1 < history->count) {
            history->entries[pos] = history->entries[pos + 1];
            pos += 1;
        }
        history->count -= 1;
    }
    HistoryEntry *entry = &history->entries[history->count];
    memset(entry->command, 0, sizeof(entry->command));
    strncpy(entry->command, command, sizeof(entry->command) - 1);
    entry->state = store_snapshot(store);
    history->count += 1;
}

int history_undo(History *history, Store *store, char *command_out) {
    if (history->count == 0) {
        return 0;
    }
    HistoryEntry *entry = &history->entries[history->count - 1];
    store_restore(store, &entry->state);
    strcpy(command_out, entry->command);
    history->count -= 1;
    return 1;
}

int history_depth(History *history) {
    return history->count;
}
