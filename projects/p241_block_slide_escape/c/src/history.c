#include "app.h"

int history_depth(const State *state)
{
    return state->history_count;
}

bool can_undo(const State *state, int count)
{
    return count >= 1 && count <= state->history_count;
}

void push_snapshot(State *state)
{
    if (state->history_count < MAX_HISTORY) {
        state->history[state->history_count] = state->core;
        state->history_count += 1;
    }
}

bool undo(State *state, int count)
{
    if (count < 1 || count > state->history_count) {
        return false;
    }
    CoreState target = state->history[state->history_count - count];
    int keep = state->history_count - count;
    while (state->history_count > keep) {
        state->history_count -= 1;
    }
    state->core = target;
    state->stats.undos += 1;
    return true;
}
