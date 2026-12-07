#include "app.h"

int history_record(State *state, const char *label) {
    if (state->history_count >= MAX_HISTORY) {
        return 0;
    }
    Snapshot *snap = &state->history[state->history_count];
    memset(snap, 0, sizeof(Snapshot));
    strncpy(snap->label, label, sizeof(snap->label) - 1);
    if (state->count > 0) {
        memcpy(snap->cars, state->cars, (size_t)state->count * sizeof(Car));
    }
    snap->count = state->count;
    snap->retired = state->retired;
    state->history_count += 1;
    return 1;
}

int history_undo(State *state, char *label_out) {
    if (state->history_count <= 0) {
        return 0;
    }
    Snapshot *snap = &state->history[state->history_count - 1];
    if (snap->count > 0) {
        memcpy(state->cars, snap->cars, (size_t)snap->count * sizeof(Car));
    }
    state->count = snap->count;
    state->retired = snap->retired;
    strncpy(label_out, snap->label, 15);
    label_out[15] = '\0';
    state->history_count -= 1;
    return 1;
}
