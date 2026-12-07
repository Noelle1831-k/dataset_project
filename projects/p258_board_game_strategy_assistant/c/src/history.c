#include "app.h"

Snapshot capture_state(const GameState *state, const char *action) {
    Snapshot snapshot;
    int i;
    memset(&snapshot, 0, sizeof(snapshot));
    strncpy(snapshot.action, action, sizeof(snapshot.action) - 1);
    snapshot.initialized = state->initialized;
    snapshot.target = state->target;
    snapshot.count = state->count;
    for (i = 0; i < state->count; i += 1) {
        snapshot.players[i] = state->players[i];
    }
    return snapshot;
}

void push_history(Snapshot *history, int *depth, const Snapshot *snapshot) {
    if (*depth < MAX_HISTORY) {
        history[*depth] = *snapshot;
        *depth += 1;
    }
}

void restore_state(GameState *state, const Snapshot *snapshot) {
    int i;
    state->initialized = snapshot->initialized;
    state->target = snapshot->target;
    state->count = snapshot->count;
    for (i = 0; i < snapshot->count; i += 1) {
        state->players[i] = snapshot->players[i];
    }
}

bool undo_history(Snapshot *history, int *depth, GameState *state, char *action) {
    Snapshot snapshot;
    if (*depth <= 0) {
        return false;
    }
    *depth -= 1;
    snapshot = history[*depth];
    restore_state(state, &snapshot);
    strncpy(action, snapshot.action, 7);
    action[7] = '\0';
    return true;
}

void clear_history(int *depth) {
    *depth = 0;
}
