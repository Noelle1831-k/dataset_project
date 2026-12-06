#include "app.h"

void history_push(State *state, const Action *action) {
    if (state->history_count < MAX_HISTORY) {
        state->history[state->history_count] = *action;
        state->history_count += 1;
    } else {
        memmove(&state->history[0], &state->history[1],
                sizeof(Action) * (size_t)(MAX_HISTORY - 1));
        state->history[MAX_HISTORY - 1] = *action;
    }
}

void history_clear(State *state) {
    state->history_count = 0;
}

char history_undo(State *state) {
    if (state->history_count == 0) {
        return '\0';
    }
    state->history_count -= 1;
    Action action = state->history[state->history_count];
    if (action.kind == 'P') {
        state_set_arrow(state, action.x, action.y, '\0');
    } else if (action.kind == 'R') {
        state_set_arrow(state, action.x, action.y, action.direction);
    } else if (action.kind == 'S') {
        state->pos_x = action.x;
        state->pos_y = action.y;
        state->moves = action.moves;
        state->won = action.won == 1;
    }
    return action.kind;
}
