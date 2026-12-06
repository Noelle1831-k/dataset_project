#include "app.h"

void history_init(History *history) {
    history->depth = 0;
    int index = 0;
    while (index < MAX_HISTORY) {
        history->frames[index].items = NULL;
        history->frames[index].count = 0;
        index += 1;
    }
}

void history_free(History *history) {
    int index = 0;
    while (index < history->depth) {
        free(history->frames[index].items);
        history->frames[index].items = NULL;
        index += 1;
    }
    history->depth = 0;
}

void history_record(History *history, const Store *store) {
    if (history->depth >= MAX_HISTORY) {
        free(history->frames[0].items);
        memmove(&history->frames[0], &history->frames[1],
                sizeof(Frame) * (size_t)(MAX_HISTORY - 1));
        history->depth -= 1;
        history->frames[MAX_HISTORY - 1].items = NULL;
    }
    int count = store->count;
    Frame *frame = &history->frames[history->depth];
    frame->items = (Vendor *)malloc(sizeof(Vendor) * (size_t)(count > 0 ? count : 1));
    if (frame->items == NULL) {
        frame->count = 0;
        return;
    }
    frame->count = count;
    if (count > 0) {
        memcpy(frame->items, store->items, sizeof(Vendor) * (size_t)count);
    }
    history->depth += 1;
}

bool history_undo(History *history, Store *store) {
    if (history->depth == 0) {
        return false;
    }
    Frame *frame = &history->frames[history->depth - 1];
    free(store->items);
    store->items = frame->items;
    store->count = frame->count;
    store->cap = frame->count;
    frame->items = NULL;
    frame->count = 0;
    history->depth -= 1;
    return true;
}

int history_depth(const History *history) {
    return history->depth;
}
