#include "app.h"

void push_history(App *state) {
    if (state->history_count >= MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                sizeof(Game) * (MAX_HISTORY - 1));
        state->history_count = MAX_HISTORY - 1;
    }
    state->history[state->history_count] = state->game;
    state->history_count += 1;
}

void cmd_undo(App *state, char *tokens[], int count) {
    if (!state->game.inited) {
        emit_err("NO_INIT");
        return;
    }
    if (count != 1 && count != 2) {
        emit_err("BAD_COUNT");
        return;
    }
    int amount = 1;
    if (count == 2) {
        if (!parse_int(tokens[1], &amount)) {
            emit_err("BAD_INT");
            return;
        }
        if (!in_range(amount, 1, 1000)) {
            emit_err("BAD_COUNT");
            return;
        }
    }
    if (amount > state->history_count) {
        emit_err("NO_UNDO");
        return;
    }
    for (int step = 0; step < amount; step += 1) {
        state->history_count -= 1;
        state->game = state->history[state->history_count];
    }
    printf("OK UNDO %d turn=%d\n", amount, state->game.turns);
}
