#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push(History *history, const char *kind, const Threat *snapshot) {
    if (history->count >= CAPACITY) {
        return;
    }
    copy_field(history->actions[history->count].kind, 16, kind);
    history->actions[history->count].snapshot = *snapshot;
    history->count += 1;
}

int history_empty(const History *history) {
    return history->count == 0;
}

int history_size(const History *history) {
    return history->count;
}

const Action *history_peek(const History *history) {
    if (history->count == 0) {
        return NULL;
    }
    return &history->actions[history->count - 1];
}

int history_undo(Store *store, History *history, char *id_out, size_t capacity) {
    if (history->count == 0) {
        return 0;
    }
    Action action = history->actions[history->count - 1];
    history->count -= 1;
    const char *id = action.snapshot.id;
    if (strcmp(action.kind, "ADD") == 0) {
        Threat discarded;
        store_remove(store, id, &discarded);
    } else if (strcmp(action.kind, "UPDATE") == 0) {
        Threat rebuilt;
        make_threat(&rebuilt, action.snapshot.id, action.snapshot.severity,
                    action.snapshot.confidence, action.snapshot.source,
                    action.snapshot.status);
        store_replace(store, id, &rebuilt);
    } else if (strcmp(action.kind, "TRIAGE") == 0) {
        Threat *current = store_find(store, id);
        if (current != NULL) {
            current->status = action.snapshot.status;
        }
    } else if (strcmp(action.kind, "REMOVE") == 0) {
        if (store_full(store)) {
            history->actions[history->count] = action;
            history->count += 1;
            return 0;
        }
        Threat rebuilt;
        make_threat(&rebuilt, action.snapshot.id, action.snapshot.severity,
                    action.snapshot.confidence, action.snapshot.source,
                    action.snapshot.status);
        store_insert(store, &rebuilt);
    }
    copy_field(id_out, capacity, id);
    return 1;
}
