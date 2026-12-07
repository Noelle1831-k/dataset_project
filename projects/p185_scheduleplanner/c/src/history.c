#include "app.h"

void push_history(Store *state, const Snapshot *snap) {
    int slot = 0;
    if (state->hist_count < MAX_HISTORY) {
        slot = (state->hist_head + state->hist_count) % MAX_HISTORY;
        state->hist_count += 1;
    } else {
        slot = state->hist_head;
        state->hist_head = (state->hist_head + 1) % MAX_HISTORY;
    }
    state->hist[slot] = *snap;
}

int history_depth(const Store *state) {
    return state->hist_count;
}

const char *undo(Store *state) {
    Snapshot snap;
    int slot = 0;
    if (state->hist_count <= 0) {
        return "NO_UNDO";
    }
    slot = (state->hist_head + state->hist_count - 1) % MAX_HISTORY;
    snap = state->hist[slot];
    state->hist_count -= 1;
    restore_store(state, &snap);
    return NULL;
}

void clear_history(Store *state) {
    state->hist_count = 0;
    state->hist_head = 0;
}
