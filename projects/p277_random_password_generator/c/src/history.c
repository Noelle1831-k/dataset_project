#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, const char *action, const char *name,
                    const Profile *before) {
    if (history->count >= MAX_HISTORY) {
        int index = 1;
        while (index < history->count) {
            history->items[index - 1] = history->items[index];
            index += 1;
        }
        history->count -= 1;
    }
    Snapshot *snapshot = &history->items[history->count];
    memset(snapshot, 0, sizeof(Snapshot));
    strncpy(snapshot->action, action, sizeof(snapshot->action) - 1);
    strncpy(snapshot->name, name, sizeof(snapshot->name) - 1);
    if (before != NULL) {
        snapshot->has_before = 1;
        snapshot->before = *before;
    }
    history->count += 1;
}

int history_undo(History *history, Store *store, Snapshot *result) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    *result = history->items[history->count];
    if (result->has_before) {
        store_upsert(store, &result->before);
    } else {
        store_remove(store, result->name);
    }
    return 1;
}
