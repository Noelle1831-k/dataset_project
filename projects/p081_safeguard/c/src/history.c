#include "app.h"

void history_init(History *history) {
    history->depth = 0;
}

int history_depth(const History *history) {
    return history->depth;
}

bool history_has_undo(const History *history) {
    if (history->depth > 0) {
        return true;
    }
    return false;
}

void history_push(History *history, const State *saved) {
    if (history->depth >= HISTORY_LIMIT) {
        for (int i = 1; i < HISTORY_LIMIT; i += 1) {
            history->snapshots[i - 1] = history->snapshots[i];
        }
        history->depth = HISTORY_LIMIT - 1;
    }
    history->snapshots[history->depth] = *saved;
    history->depth += 1;
}

int history_undo(History *history, State *state) {
    if (history->depth <= 0) {
        return -1;
    }
    history->depth -= 1;
    *state = history->snapshots[history->depth];
    return history->depth;
}
