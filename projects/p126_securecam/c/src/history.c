#include "app.h"

void push_history(State *state) {
    if (state->hist_count >= MAX_HISTORY) {
        state_snapshot(state, &state->history[state->hist_start]);
        state->hist_start = (state->hist_start + 1) % MAX_HISTORY;
        return;
    }
    int slot = (state->hist_start + state->hist_count) % MAX_HISTORY;
    state_snapshot(state, &state->history[slot]);
    state->hist_count += 1;
}

int history_depth(const State *state) {
    return state->hist_count;
}

void do_undo(State *state, const TokenList *tokens, Result *out) {
    int steps = 0;
    if (tokens->count == 1) {
        steps = 1;
    } else if (tokens->count == 2) {
        Bounded parsed = parse_bounded(tokens->items[1], 0, 1000);
        if (!parsed.ok) {
            result_add(out, "%s", parsed.code);
            return;
        }
        steps = parsed.value;
    } else {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    int available = history_depth(state);
    int applied = steps;
    if (applied > available) {
        applied = available;
    }
    if (applied == 0) {
        result_add(out, "OK UNDO 0");
        return;
    }
    int keep = available - applied;
    int slot = (state->hist_start + keep) % MAX_HISTORY;
    state_restore(state, &state->history[slot]);
    state->hist_count = keep;
    result_add(out, "OK UNDO %d", applied);
}

const Snapshot *peek_history(const State *state) {
    if (state->hist_count <= 0) {
        return NULL;
    }
    int slot = (state->hist_start + state->hist_count - 1) % MAX_HISTORY;
    return &state->history[slot];
}
