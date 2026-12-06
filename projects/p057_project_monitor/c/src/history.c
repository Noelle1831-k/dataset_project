#include "app.h"

void history_push(State *state) {
    Snapshot *snap;
    int index;
    if (state->history_count >= PM_MAX_HISTORY) {
        for (index = 1; index < state->history_count; index += 1) {
            state->history[index - 1] = state->history[index];
        }
        state->history_count -= 1;
    }
    snap = &state->history[state->history_count];
    snap->project_count = state->project_count;
    snap->tick = state->tick;
    snap->budget_used = state->budget_used;
    memcpy(snap->projects, state->projects, sizeof(Project) * (size_t)state->project_count);
    state->history_count += 1;
}

int history_undo(State *state) {
    Snapshot *snap;
    if (state->history_count <= 0) {
        return 0;
    }
    state->history_count -= 1;
    snap = &state->history[state->history_count];
    state->project_count = snap->project_count;
    state->tick = snap->tick;
    state->budget_used = snap->budget_used;
    memcpy(state->projects, snap->projects, sizeof(Project) * (size_t)snap->project_count);
    return 1;
}
