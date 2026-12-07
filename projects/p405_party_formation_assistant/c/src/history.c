#include "app.h"

void history_init(History *history) {
    history->frames = (Snapshot *)malloc(sizeof(Snapshot) * MAX_HISTORY);
    history->count = 0;
}

void history_free(History *history) {
    free(history->frames);
    history->frames = NULL;
}

void history_reset(History *history) {
    history->count = 0;
}

void history_push(History *history, const Store *store) {
    if (history->frames == NULL) {
        return;
    }
    if (history->count >= MAX_HISTORY) {
        memmove(history->frames, history->frames + 1,
                sizeof(Snapshot) * (size_t)(MAX_HISTORY - 1));
        history->count -= 1;
    }
    store_snapshot(store, &history->frames[history->count]);
    history->count += 1;
}

int history_undo(History *history, Store *store) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    store_restore(store, &history->frames[history->count]);
    return 1;
}
