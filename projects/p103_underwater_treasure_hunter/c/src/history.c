#include "app.h"

void push_history(State *state) {
    if (state->history_count >= MAX_HISTORY) {
        for (int index = 1; index < MAX_HISTORY; index += 1) {
            state->history[index - 1] = state->history[index];
        }
        state->history_count = MAX_HISTORY - 1;
    }
    Snapshot *snapshot = &state->history[state->history_count];
    take_snapshot(state, snapshot);
    state->history_count += 1;
}

void undo_command(State *state) {
    if (state->history_count == 0) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    state->history_count -= 1;
    const Snapshot *snapshot = &state->history[state->history_count];
    restore_snapshot(state, snapshot);
    state->undos += 1;
    printf("OK UNDO actions=%d oxygen=%d\n", state->ops, state->oxygen);
}
