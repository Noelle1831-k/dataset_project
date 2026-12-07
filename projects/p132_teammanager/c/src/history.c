#include "app.h"

void history_reset(TeamState *state) {
    state->undo_count = 0;
}

void history_push(TeamState *state) {
    int i;
    if (state->undo_count >= MAX_DEPTH) {
        for (i = 1; i < MAX_DEPTH; i += 1) {
            state->undo_stack[i - 1] = state->undo_stack[i];
        }
        state->undo_count = MAX_DEPTH - 1;
    }
    clone_state(state, &state->undo_stack[state->undo_count]);
    state->undo_count += 1;
}

int history_pop(TeamState *state, Snapshot *out) {
    if (state->undo_count <= 0) {
        return 0;
    }
    state->undo_count -= 1;
    *out = state->undo_stack[state->undo_count];
    return 1;
}

int history_restore(TeamState *state, const Snapshot *snap) {
    int i;
    state->budget = snap->budget;
    state->roster_limit = snap->roster_limit;
    state->tick = snap->tick;
    state->points = snap->points;
    state->wins = snap->wins;
    state->draws = snap->draws;
    state->losses = snap->losses;
    state->matches = snap->matches;
    state->player_count = snap->player_count;
    for (i = 0; i < snap->player_count; i += 1) {
        state->players[i] = snap->players[i];
    }
    return state->player_count;
}

int history_depth(const TeamState *state) {
    return state->undo_count;
}
