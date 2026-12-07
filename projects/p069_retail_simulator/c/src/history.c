#include "app.h"

void trim_history(History *history) {
    while (history->count >= MAX_HISTORY) {
        int index = 1;
        while (index < history->count) {
            history->snaps[index - 1] = history->snaps[index];
            index += 1;
        }
        history->count -= 1;
    }
}

void record_snapshot(Store *store, History *history) {
    if (!store->ready) {
        return;
    }
    trim_history(history);
    make_snapshot(store, &history->snaps[history->count]);
    history->count += 1;
}

int history_depth(const History *history) {
    int depth = 0;
    int index = 0;
    while (index < history->count) {
        depth += 1;
        index += 1;
    }
    return depth;
}

const char *undo_last(Store *store, History *history, int count) {
    int depth = history_depth(history);
    if (count < 1 || count > depth) {
        return "ERR_HISTORY";
    }
    int reverted = 0;
    while (reverted < count) {
        Snapshot *snap = &history->snaps[history->count - 1];
        restore_snapshot(store, snap);
        history->count -= 1;
        reverted += 1;
    }
    return NULL;
}
