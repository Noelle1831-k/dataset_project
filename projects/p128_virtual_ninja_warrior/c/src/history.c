#include "app.h"

void record_history(GameState *state) {
    if (state->history_count >= MAX_HISTORY) {
        for (int index = 1; index < state->history_count; index += 1) {
            state->history[index - 1] = state->history[index];
        }
        state->history_count -= 1;
    }
    make_snapshot(state, &state->history[state->history_count]);
    state->history_count += 1;
}

int history_depth(const GameState *state) {
    return state->history_count;
}

bool undo_state(GameState *state, int *tick_out) {
    if (state->history_count <= 0) {
        return false;
    }
    state->history_count -= 1;
    Snapshot *saved = &state->history[state->history_count];
    state->level = saved->level;
    state->energy = saved->energy;
    state->max_energy = saved->max_energy;
    state->stealth = saved->stealth;
    state->position = saved->position;
    state->score = saved->score;
    state->tick = saved->tick;
    state->defeated = saved->defeated;
    state->down = saved->down;
    state->enemy_count = saved->enemy_count;
    for (int index = 0; index < saved->enemy_count; index += 1) {
        state->enemies[index] = saved->enemies[index];
    }
    *tick_out = saved->tick;
    return true;
}

void clear_history(GameState *state) {
    state->history_count = 0;
}
