#include "app.h"

void history_push(State *state) {
    int index;
    if (!state->has_hero || state->history == NULL) {
        return;
    }
    if (state->nhistory < MAX_HISTORY) {
        index = (state->hstart + state->nhistory) % MAX_HISTORY;
        snapshot_state(state, &state->history[index]);
        state->nhistory++;
    } else {
        snapshot_state(state, &state->history[state->hstart]);
        state->hstart = (state->hstart + 1) % MAX_HISTORY;
    }
}

int history_undo(State *state, int steps) {
    int actual;
    int offset;
    int index;
    if (state->nhistory == 0) {
        return 0;
    }
    actual = steps;
    if (actual > state->nhistory) {
        actual = state->nhistory;
    }
    offset = state->nhistory - actual;
    index = (state->hstart + offset) % MAX_HISTORY;
    restore_state(state, &state->history[index]);
    state->nhistory = offset;
    return actual;
}

int history_depth(const State *state) {
    return state->nhistory;
}
