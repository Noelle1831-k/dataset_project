#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

void history_push(History *history, const State *state) {
    int i = 0;
    if (history->count >= MAX_HISTORY) {
        for (i = 0; i + 1 < history->count; i++) {
            history->snaps[i] = history->snaps[i + 1];
        }
        history->count -= 1;
    }
    history->snaps[history->count] = *state;
    history->count += 1;
}

int history_pop(History *history, State *out) {
    if (history->count <= 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->snaps[history->count];
    return 1;
}

int history_depth(const History *history) {
    return history->count;
}

int undo(State *state, History *history, const Tokens *toks, Buffer *out) {
    State snapshot;
    if (!need(toks, 1)) {
        return 0;
    }
    if (!history_pop(history, &snapshot)) {
        return fail("UNDO_EMPTY");
    }
    *state = snapshot;
    buf_add(out, "OK UNDO %d", history_depth(history));
    return 1;
}
