#include "app.h"

void history_init(History *history) {
    history->count = 0;
    memset(history->entries, 0, sizeof(history->entries));
}

void history_push(History *history, const char *kind, const Trip *trip) {
    if (history->count >= STACK_LIMIT) {
        memmove(&history->entries[0], &history->entries[1],
                sizeof(Action) * (STACK_LIMIT - 1));
        history->count = STACK_LIMIT - 1;
    }
    Action *slot = &history->entries[history->count];
    memset(slot, 0, sizeof(Action));
    strncpy(slot->kind, kind, 7);
    slot->kind[7] = '\0';
    slot->snapshot = *trip;
    slot->active = true;
    history->count += 1;
}

ErrCode history_undo(History *history, Store *store, char *affected) {
    if (history->count <= 0) {
        return ERR_EMPTY;
    }
    history->count -= 1;
    Action last = history->entries[history->count];
    if (strcmp(last.kind, "ADD") == 0) {
        store_remove(store, last.snapshot.id);
    } else {
        store_put(store, &last.snapshot);
    }
    strncpy(affected, last.snapshot.id, NAME_LEN - 1);
    affected[NAME_LEN - 1] = '\0';
    return ERR_NONE;
}
