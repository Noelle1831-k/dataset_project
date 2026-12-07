/* Bounded undo stack that stores full-registry snapshots. */

#include "app.h"

void history_init(History *history) {
    history->count = 0;
    history->limit = UNDO_LIMIT;
}

int history_depth(const History *history) {
    return history->count;
}

int history_push(History *history, const Store *store) {
    if (history->count >= history->limit) {
        free(history->frames[0]);
        for (int i = 1; i < history->count; i += 1) {
            history->frames[i - 1] = history->frames[i];
        }
        history->count -= 1;
    }
    Store *frame = (Store *)malloc(sizeof(Store));
    if (frame == NULL) {
        return -1;
    }
    clone_store(frame, store);
    history->frames[history->count] = frame;
    history->count += 1;
    return history->count;
}

int history_discard(History *history) {
    if (history->count > 0) {
        history->count -= 1;
        free(history->frames[history->count]);
    }
    return history->count;
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return -1;
    }
    history->count -= 1;
    Store *frame = history->frames[history->count];
    restore_store(store, frame);
    free(frame);
    return history->count;
}

int handle_undo(Store *store, History *history) {
    int remaining = history_undo(history, store);
    if (remaining < 0) {
        printf("ERR UNDO_EMPTY\n");
        return 0;
    }
    printf("OK UNDO %d\n", remaining);
    return 1;
}
