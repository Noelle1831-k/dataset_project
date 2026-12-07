#include "app.h"

int history_record(State *state) {
    if (state->history_count >= MAX_HISTORY) {
        for (int i = 1; i < state->history_count; i += 1) {
            state->history[i - 1] = state->history[i];
        }
        state->history_count = MAX_HISTORY - 1;
    }
    snapshot_map(state, &state->history[state->history_count]);
    state->history_count += 1;
    return state->history_count;
}

const char *undo(State *state) {
    const char *error = ensure_ready(state);
    if (error != NULL) {
        return error;
    }
    if (state->history_count == 0) {
        return "EMPTY_HISTORY";
    }
    state->history_count -= 1;
    restore_map(state, &state->history[state->history_count]);
    return NULL;
}

int history_depth(const State *state) {
    int total = 0;
    for (int i = 0; i < state->history_count; i += 1) {
        total += 1;
    }
    return total;
}
