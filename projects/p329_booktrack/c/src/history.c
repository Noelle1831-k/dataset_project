#include "app.h"

void history_init(History *history, int limit) {
    history->snapshots = NULL;
    history->count = 0;
    history->capacity = 0;
    history->limit = limit;
}

void history_free(History *history) {
    int index = 0;
    while (index < history->count) {
        snapshot_free(&history->snapshots[index]);
        index += 1;
    }
    free(history->snapshots);
    history->snapshots = NULL;
    history->count = 0;
    history->capacity = 0;
}

static int history_reserve(History *history, int needed) {
    if (needed <= history->capacity) {
        return 0;
    }
    int capacity = history->capacity == 0 ? 8 : history->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    Snapshot *snapshots = (Snapshot *)realloc(
        history->snapshots, sizeof(Snapshot) * (size_t)capacity
    );
    if (snapshots == NULL) {
        return -1;
    }
    history->snapshots = snapshots;
    history->capacity = capacity;
    return 0;
}

void history_record(History *history, Snapshot snapshot) {
    if (history->count >= history->limit) {
        snapshot_free(&history->snapshots[0]);
        if (history->count > 1) {
            memmove(&history->snapshots[0], &history->snapshots[1],
                    sizeof(Snapshot) * (size_t)(history->count - 1));
        }
        history->count -= 1;
    }
    if (history_reserve(history, history->count + 1) != 0) {
        snapshot_free(&snapshot);
        return;
    }
    history->snapshots[history->count] = snapshot;
    history->count += 1;
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return -1;
    }
    history->count -= 1;
    Snapshot snapshot = history->snapshots[history->count];
    store_restore(store, &snapshot);
    snapshot_free(&snapshot);
    return history->count;
}

void command_undo(Store *store, History *history, Response *response) {
    int depth = history_undo(history, store);
    if (depth < 0) {
        response_add(response, "ERR EMPTY");
        return;
    }
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK UNDO %d", depth);
    response_add(response, buffer);
}
