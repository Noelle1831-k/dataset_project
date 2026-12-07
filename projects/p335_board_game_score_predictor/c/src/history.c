#include "app.h"

void history_init(History *history) {
    history->entries = NULL;
    history->count = 0;
    history->room = 0;
}

void history_clear(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->room = 0;
}

static int history_reserve(History *history) {
    if (history->count < history->room) {
        return 1;
    }
    int next = history->room == 0 ? 8 : history->room * 2;
    HistoryEntry *fresh = (HistoryEntry *)realloc(
        history->entries, sizeof(HistoryEntry) * (size_t)next);
    if (fresh == NULL) {
        return 0;
    }
    history->entries = fresh;
    history->room = next;
    return 1;
}

int push_add(History *history, int pid) {
    if (!history_reserve(history)) {
        return 0;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = KIND_ADD;
    entry->pid = pid;
    entry->has_snap = 0;
    memset(&entry->snap, 0, sizeof(Player));
    history->count += 1;
    return 1;
}

int push_record(History *history, int pid, const Player *snapshot) {
    if (!history_reserve(history)) {
        return 0;
    }
    HistoryEntry *entry = &history->entries[history->count];
    entry->kind = KIND_RECORD;
    entry->pid = pid;
    entry->has_snap = 1;
    snapshot_player(&entry->snap, snapshot);
    history->count += 1;
    return 1;
}

int history_depth(const History *history) {
    return history->count;
}

HistoryEntry *peek_entry(History *history) {
    if (history->count == 0) {
        return NULL;
    }
    return &history->entries[history->count - 1];
}

int drop_entry(History *history) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    return 1;
}

void history_free(History *history) {
    free(history->entries);
    history->entries = NULL;
    history->count = 0;
    history->room = 0;
}

UndoResult perform_undo(Store *store, History *history) {
    UndoResult result;
    result.ok = 0;
    result.kind = "EMPTY_HISTORY";
    result.pid = 0;
    if (history->count == 0) {
        return result;
    }
    if (!store->initialized) {
        result.kind = "NO_INIT";
        return result;
    }
    HistoryEntry entry = history->entries[history->count - 1];
    history->count -= 1;
    result.pid = entry.pid;
    if (entry.kind == KIND_ADD) {
        if (!remove_player(store, entry.pid)) {
            result.kind = "NO_PLAYER";
            return result;
        }
        result.ok = 1;
        result.kind = "ADD";
        return result;
    }
    int index = find_index(store, entry.pid);
    if (index < 0) {
        result.kind = "NO_PLAYER";
        return result;
    }
    restore_player(store, index, &entry.snap);
    result.ok = 1;
    result.kind = "RECORD";
    return result;
}
