#include "app.h"

void history_init(History *history) {
    history->items = NULL;
    history->size = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    free(history->items);
    history_init(history);
}

static bool ensure_history_capacity(History *history) {
    Snapshot *grown = NULL;
    int next = 0;
    if (history->size < history->capacity) {
        return true;
    }
    next = history->capacity == 0 ? 8 : history->capacity * 2;
    grown = (Snapshot *)realloc(history->items, (size_t)next * sizeof(Snapshot));
    if (grown == NULL) {
        return false;
    }
    history->items = grown;
    history->capacity = next;
    return true;
}

bool history_push(History *history, const char *kind, int record_id,
                  const Record *before, const Record *after) {
    Snapshot snapshot;
    if (!ensure_history_capacity(history)) {
        return false;
    }
    memset(&snapshot, 0, sizeof(snapshot));
    copy_text(snapshot.kind, sizeof(snapshot.kind), kind);
    snapshot.id = record_id;
    if (before != NULL) {
        snapshot.before = *before;
        snapshot.has_before = true;
    }
    if (after != NULL) {
        snapshot.after = *after;
        snapshot.has_after = true;
    }
    history->items[history->size] = snapshot;
    history->size += 1;
    return true;
}

bool history_pop(History *history, Snapshot *out) {
    if (history->size == 0) {
        return false;
    }
    history->size -= 1;
    *out = history->items[history->size];
    return true;
}

int history_depth(const History *history) {
    return history->size;
}
