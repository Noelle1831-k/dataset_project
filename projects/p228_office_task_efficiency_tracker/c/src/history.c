#include "app.h"

void history_init(History *history)
{
    history->count = 0;
    history->undos = 0;
}

int history_depth(const History *history)
{
    return history->count;
}

void history_record(History *history, const Store *store)
{
    if (history->count >= MAX_HISTORY) {
        int i = 0;
        while (i + 1 < history->count) {
            history->frames[i] = history->frames[i + 1];
            i += 1;
        }
        history->count -= 1;
    }
    Frame *frame = &history->frames[history->count];
    frame->count = store->count;
    int i = 0;
    while (i < store->count) {
        frame->tasks[i] = store->tasks[i];
        i += 1;
    }
    history->count += 1;
}

void history_discard(History *history)
{
    if (history->count > 0) {
        history->count -= 1;
    }
}

int history_undo(History *history, Store *store)
{
    if (history->count == 0) {
        return -1;
    }
    history->count -= 1;
    Frame *frame = &history->frames[history->count];
    store->count = frame->count;
    int i = 0;
    while (i < frame->count) {
        store->tasks[i] = frame->tasks[i];
        i += 1;
    }
    store_rebuild_index(store);
    history->undos += 1;
    return history->count;
}

void history_reset(History *history)
{
    history->count = 0;
    history->undos = 0;
}
