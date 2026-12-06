#include "app.h"

void push_history(State *state, const char *kind, int ref) {
    if (state->history_count >= MAX_HISTORY) {
        int shift = 1;
        while (shift < state->history_count) {
            state->history[shift - 1] = state->history[shift];
            shift += 1;
        }
        state->history_count -= 1;
    }
    Snapshot *snapshot = &state->history[state->history_count];
    memset(snapshot, 0, sizeof(Snapshot));
    size_t width = strlen(kind);
    if (width >= sizeof(snapshot->kind)) {
        width = sizeof(snapshot->kind) - 1;
    }
    memcpy(snapshot->kind, kind, width);
    snapshot->kind[width] = '\0';
    snapshot->ref = ref;
    snapshot->sides = state->sides;
    snapshot->dice = state->dice;
    snapshot->levels = state->levels;
    snapshot->rng = state->rng;
    snapshot->next_id = state->next_id;
    snapshot->count = state->roll_count;
    state->history_count += 1;
}

bool undo(State *state, Snapshot *out) {
    if (state->history_count <= 0) {
        return false;
    }
    state->history_count -= 1;
    *out = state->history[state->history_count];
    state->sides = out->sides;
    state->dice = out->dice;
    state->levels = out->levels;
    state->rng = out->rng;
    state->next_id = out->next_id;
    if (out->count < state->roll_count) {
        state->roll_count = out->count;
    }
    return true;
}
