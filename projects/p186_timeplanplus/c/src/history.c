#include "app.h"

static void record_snapshot(Snapshot *stack, int *length, const AppState *state) {
    if (*length < MAX_UNDO) {
        clone_state(state, &stack[*length]);
        *length += 1;
    } else {
        memmove(&stack[0], &stack[1], sizeof(Snapshot) * (size_t)(MAX_UNDO - 1));
        clone_state(state, &stack[MAX_UNDO - 1]);
    }
}

void push_snapshot(AppState *state) {
    record_snapshot(state->undo, &state->undo_len, state);
}

void do_undo(AppState *state, char *out, size_t cap) {
    if (state->undo_len == 0) {
        snprintf(out, cap, "ERR NO_UNDO");
        return;
    }
    record_snapshot(state->redo, &state->redo_len, state);
    state->undo_len -= 1;
    restore_state(state, &state->undo[state->undo_len]);
    snprintf(out, cap, "OK UNDO %d %d", state->undo_len, state->redo_len);
}

void do_redo(AppState *state, char *out, size_t cap) {
    if (state->redo_len == 0) {
        snprintf(out, cap, "ERR NO_REDO");
        return;
    }
    record_snapshot(state->undo, &state->undo_len, state);
    state->redo_len -= 1;
    restore_state(state, &state->redo[state->redo_len]);
    snprintf(out, cap, "OK REDO %d %d", state->undo_len, state->redo_len);
}
