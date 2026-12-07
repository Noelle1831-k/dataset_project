#include "app.h"

int history_init(History *history, int limit) {
    history->frames = (Store *)malloc(sizeof(Store) * (size_t)limit);
    if (history->frames == NULL) {
        history->count = 0;
        history->limit = 0;
        return 0;
    }
    history->count = 0;
    history->limit = limit;
    return 1;
}

void history_free(History *history) {
    free(history->frames);
    history->frames = NULL;
    history->count = 0;
    history->limit = 0;
}

void push_snapshot(History *history, const Store *store) {
    if (history->limit <= 0 || history->frames == NULL) {
        return;
    }
    if (history->count >= history->limit) {
        memmove(history->frames, history->frames + 1,
                sizeof(Store) * (size_t)(history->limit - 1));
        history->count = history->limit - 1;
    }
    history->frames[history->count] = *store;
    history->count += 1;
}

int rollback(History *history, Store *store) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *store = history->frames[history->count];
    return 1;
}

void clear_history(History *history) {
    history->count = 0;
}
