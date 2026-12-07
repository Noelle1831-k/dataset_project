#include "app.h"

void history_record(History *history, Store *store, const char *action) {
    if (history->depth >= HISTORY_MAX) {
        free(history->frames[0].items);
        for (int i = 1; i < history->depth; ++i) {
            history->frames[i - 1] = history->frames[i];
        }
        history->depth -= 1;
    }
    int count = 0;
    Snippet *copy = store_snapshot(store, &count);
    if (copy == NULL) {
        return;
    }
    Frame *frame = &history->frames[history->depth];
    strcpy(frame->action, action);
    frame->items = copy;
    frame->count = count;
    history->depth += 1;
}

int history_undo(History *history, Store *store, char *action) {
    if (history->depth < 1) {
        return 0;
    }
    history->depth -= 1;
    Frame *frame = &history->frames[history->depth];
    free(store->items);
    store->items = frame->items;
    store->count = frame->count;
    store->capacity = frame->count;
    strcpy(action, frame->action);
    frame->items = NULL;
    return 1;
}

void history_free(History *history) {
    for (int i = 0; i < history->depth; ++i) {
        free(history->frames[i].items);
        history->frames[i].items = NULL;
    }
    history->depth = 0;
}
