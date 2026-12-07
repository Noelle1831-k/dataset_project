#include "app.h"

void take_snapshot(State *state) {
    if (state->history_count == MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                sizeof(HistoryEntry) * (MAX_HISTORY - 1));
        state->history_count -= 1;
    }
    HistoryEntry *entry = &state->history[state->history_count];
    entry->size = state->size;
    entry->score = state->score;
    entry->steps = state->steps;
    entry->seq_pos = state->seq_pos;
    entry->active = state->active ? 1 : 0;
    entry->lb_len = state->leaderboard_count;
    int index = 0;
    for (int r = 0; r < state->size; ++r) {
        for (int c = 0; c < state->size; ++c) {
            entry->cells[index] = state->grid[r][c];
            index += 1;
        }
    }
    state->history_count += 1;
}

void restore(State *state, const HistoryEntry *entry) {
    int index = 0;
    for (int r = 0; r < entry->size; ++r) {
        for (int c = 0; c < entry->size; ++c) {
            state->grid[r][c] = entry->cells[index];
            index += 1;
        }
    }
    state->score = entry->score;
    state->steps = entry->steps;
    state->seq_pos = entry->seq_pos;
    state->active = entry->active != 0;
    while (state->leaderboard_count > entry->lb_len) {
        state->leaderboard_count -= 1;
    }
}

void cmd_undo(State *state, const Command *command) {
    if (command->argc != 0) {
        printf("ERR ARGS\n");
        return;
    }
    if (state->history_count == 0) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    state->history_count -= 1;
    HistoryEntry entry = state->history[state->history_count];
    restore(state, &entry);
    printf("UNDO score=%d steps=%d\n", state->score, state->steps);
}
