#include "app.h"

void history_init(History *history) {
    history->entries = NULL;
    history->count = 0;
    history->cap = 0;
    history->applied = 0;
}

int history_depth(const History *history) {
    return history->count;
}

static void history_make_room(History *history) {
    if (history->count < history->cap) {
        return;
    }
    if (history->cap >= HISTORY_CAP) {
        snapshot_free(&history->entries[0].snap);
        for (int i = 0; i + 1 < history->count; i += 1) {
            history->entries[i] = history->entries[i + 1];
        }
        history->count -= 1;
        return;
    }
    int nextCap = history->cap == 0 ? 8 : history->cap * 2;
    HistoryEntry *grown = (HistoryEntry *)realloc(history->entries, sizeof(HistoryEntry) * (size_t)nextCap);
    if (grown == NULL) {
        return;
    }
    history->entries = grown;
    history->cap = nextCap;
}

void history_record(Store *store, History *history, const char *command) {
    Snapshot snap = snapshot_make(store);
    history_make_room(history);
    if (history->count >= history->cap) {
        snapshot_free(&snap);
        return;
    }
    HistoryEntry *entry = &history->entries[history->count];
    snprintf(entry->command, sizeof(entry->command), "%s", command);
    entry->snap = snap;
    history->count += 1;
}

void history_undo(Store *store, History *history, int count, Result *res) {
    if (!need_args(count, 1)) {
        res_err(res, "ARGS");
        return;
    }
    if (history_depth(history) == 0) {
        res_err(res, "EMPTY");
        return;
    }
    HistoryEntry *entry = &history->entries[history->count - 1];
    char command[10];
    snprintf(command, sizeof(command), "%s", entry->command);
    store_restore(store, &entry->snap);
    snapshot_free(&entry->snap);
    history->count -= 1;
    history->applied += 1;
    res_add(res, "OK UNDO %s", command);
}
