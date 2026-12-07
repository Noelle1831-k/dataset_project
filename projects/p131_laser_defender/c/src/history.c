#include "app.h"

void history_capture(const GameState *state, Snapshot *snapshot) {
    snapshot->ship = state->ship;
    memcpy(snapshot->entities, state->entities, (size_t)state->entity_count * sizeof(Entity));
    snapshot->entity_count = state->entity_count;
    snapshot->tick = state->tick;
    snapshot->score = state->score;
    snapshot->kills = state->kills;
    snapshot->damage = state->damage;
}

void history_push(GameState *state) {
    if (state->history_count >= MAX_HISTORY) {
        int move_count = MAX_HISTORY - 1;
        memmove(&state->history[0], &state->history[1],
                (size_t)move_count * sizeof(Snapshot));
        state->history_count = move_count;
    }
    history_capture(state, &state->history[state->history_count]);
    state->history_count += 1;
}

int history_depth(const GameState *state) {
    return state->history_count;
}

const char *history_undo(GameState *state, int amount) {
    if (amount < 1 || amount > MAX_HISTORY) {
        return "ARG";
    }
    int depth_now = history_depth(state);
    if (amount > depth_now) {
        return "HISTORY";
    }
    Snapshot *snapshot = &state->history[depth_now - amount];
    state->ship = snapshot->ship;
    memcpy(state->entities, snapshot->entities, (size_t)snapshot->entity_count * sizeof(Entity));
    state->entity_count = snapshot->entity_count;
    state->tick = snapshot->tick;
    state->score = snapshot->score;
    state->kills = snapshot->kills;
    state->damage = snapshot->damage;
    state->history_count = depth_now - amount;
    return NULL;
}
