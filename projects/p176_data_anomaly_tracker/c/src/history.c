#include "app.h"

void take_snapshot(State *state) {
    if (state->snapshot_count >= MAX_SNAPSHOTS) {
        free_snapshot(&state->snapshots[0]);
        for (int i = 1; i < state->snapshot_count; i += 1) {
            state->snapshots[i - 1] = state->snapshots[i];
        }
        state->snapshot_count -= 1;
    }
    int index = state->snapshot_count;
    clone_core(&state->snapshots[index], state);
    state->snapshot_count += 1;
}

void undo(State *state, char *out, int cap) {
    if (state->snapshot_count == 0) {
        snprintf(out, (size_t)cap, "ERR STATE");
        return;
    }
    state->snapshot_count -= 1;
    Snapshot *saved = &state->snapshots[state->snapshot_count];
    restore_core(state, saved);
    snprintf(out, (size_t)cap, "OK UNDO");
}
