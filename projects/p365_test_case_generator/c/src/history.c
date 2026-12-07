#include "app.h"

void history_push(History *history, const Store *store, const char *label) {
    (void)label;
    if (history->depth >= MAX_HISTORY) {
        memmove(&history->snaps[0], &history->snaps[1], sizeof(Store) * (MAX_HISTORY - 1));
        history->depth = MAX_HISTORY - 1;
    }
    history->snaps[history->depth] = *store;
    history->depth += 1;
}

int history_depth(const History *history) {
    return history->depth;
}

bool history_undo(History *history, Store *out) {
    if (history->depth == 0) {
        return false;
    }
    history->depth -= 1;
    *out = history->snaps[history->depth];
    return true;
}
