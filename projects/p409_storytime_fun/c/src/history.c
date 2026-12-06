#include "app.h"

void history_init(History *history) {
    history->depth = 0;
    history->capacity = MAX_HISTORY;
    history->snapshots = (State *)malloc(sizeof(State) * (size_t)MAX_HISTORY);
    if (history->snapshots == NULL) {
        history->capacity = 0;
    }
}

void history_free(History *history) {
    if (history->snapshots != NULL) {
        free(history->snapshots);
        history->snapshots = NULL;
    }
    history->depth = 0;
    history->capacity = 0;
}

void push_history(History *history, const State *state) {
    if (history->capacity == 0 || history->snapshots == NULL) {
        return;
    }
    if (history->depth >= history->capacity) {
        for (int i = 0; i + 1 < history->depth; i += 1) {
            history->snapshots[i] = history->snapshots[i + 1];
        }
        history->depth -= 1;
    }
    history->snapshots[history->depth] = *state;
    history->depth += 1;
}

int undo_history(History *history, State *state) {
    if (history->depth <= 0) {
        return -1;
    }
    history->depth -= 1;
    *state = history->snapshots[history->depth];
    return history->depth;
}
