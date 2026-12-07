#include "app.h"

void record(State *state, const char *label) {
    if (state->history_count >= MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; i += 1) {
            state->history[i - 1] = state->history[i];
        }
        state->history_count = MAX_HISTORY - 1;
    }
    Snapshot *entry = &state->history[state->history_count];
    *entry = snapshot(state);
    strncpy(entry->label, label, 31);
    entry->label[31] = '\0';
    state->history_count += 1;
}

void undo(State *state, char *out, size_t cap) {
    if (state->history_count == 0) {
        buf_add(out, cap, "ERR NO_UNDO");
        return;
    }
    Snapshot entry = state->history[state->history_count - 1];
    state->history_count -= 1;
    restore(state, &entry);
    buf_add(out, cap, "OK UNDO ");
    buf_add_int(out, cap, state->history_count);
}

int depth(const State *state) {
    return state->history_count;
}

const char *last_label(const State *state) {
    if (state->history_count == 0) {
        return "-";
    }
    return state->history[state->history_count - 1].label;
}
