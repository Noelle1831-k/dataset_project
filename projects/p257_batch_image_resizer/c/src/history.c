#include "app.h"

static void copy_label(char *dest, size_t capacity, const char *label) {
    size_t length = strlen(label);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(dest, label, length);
    dest[length] = '\0';
}

void history_record(State *state, const char *label, const ImageTable *saved) {
    int position = state->history_count;
    if (position >= MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Snapshot));
        position = MAX_HISTORY - 1;
        state->history_count = position;
    }
    table_copy(&state->history[position].table, saved);
    copy_label(state->history[position].label,
               sizeof(state->history[position].label), label);
    state->history_count += 1;
}

const char *history_undo(State *state, char *label, size_t capacity) {
    if (state->history_count <= 0) {
        return "EMPTY_HISTORY";
    }
    state->history_count -= 1;
    table_copy(&state->table, &state->history[state->history_count].table);
    copy_label(label, capacity, state->history[state->history_count].label);
    return NULL;
}

int history_depth(const State *state) {
    return state->history_count;
}
