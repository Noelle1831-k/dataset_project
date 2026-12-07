#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void push_snapshot(History *history, const State *state) {
    if (history->count >= MAX_DEPTH) {
        free(history->items[0]);
        int i = 1;
        while (i < history->count) {
            history->items[i - 1] = history->items[i];
            i += 1;
        }
        history->count -= 1;
    }
    State *copy = (State *)malloc(sizeof(State));
    if (copy == NULL) {
        return;
    }
    clone_state(copy, state);
    history->items[history->count] = copy;
    history->count += 1;
}

bool rollback_state(History *history, State *state) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    State *snapshot = history->items[history->count];
    clone_state(state, snapshot);
    free(snapshot);
    return true;
}

int history_depth(const History *history) {
    return history->count;
}
