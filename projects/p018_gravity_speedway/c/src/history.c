#include "app.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

void record(RaceState *state, const char *label) {
    capture(state, label);
}

bool discard(RaceState *state) {
    if (state->undo_count > 0) {
        state->undo_count -= 1;
        return true;
    }
    return false;
}

int undo_depth(const RaceState *state) {
    return state->undo_count;
}

void apply_undo(RaceState *state, int count, char tokens[][TOKEN_MAX], Lines *out) {
    (void)tokens;
    if (!arity_ok(count, 0)) {
        push_line(out, "ERR ARGS");
        return;
    }
    const char *label = restore(state);
    if (label == NULL) {
        push_line(out, "ERR UNDO");
        return;
    }
    char buf[LINE_MAX_LEN];
    snprintf(buf, sizeof(buf), "OK UNDO %s", label);
    push_line(out, buf);
}

const char *replay_label(const RaceState *state, int index) {
    if (index < 0 || index >= state->undo_count) {
        return "-";
    }
    return state->undo[index].label;
}
