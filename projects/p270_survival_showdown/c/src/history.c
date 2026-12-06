#include "app.h"

void history_clear(History *history) {
    history->depth = 0;
}

void history_record(History *history, const GameState *state) {
    if (history->depth < HISTORY_DEPTH) {
        state_clone(state, &history->slots[history->depth]);
        history->depth += 1;
        return;
    }
    int index = 0;
    while (index + 1 < HISTORY_DEPTH) {
        history->slots[index] = history->slots[index + 1];
        index += 1;
    }
    state_clone(state, &history->slots[HISTORY_DEPTH - 1]);
}

void history_drop_last(History *history) {
    if (history->depth > 0) {
        history->depth -= 1;
    }
}

int history_undo(History *history, GameState *out) {
    if (history->depth == 0) {
        set_error("NO_UNDO");
        return 0;
    }
    history->depth -= 1;
    state_clone(&history->slots[history->depth], out);
    return 1;
}

void print_undo(const GameState *state) {
    printf("UNDO ok tick=%d enemies=%d hp=%d\n", state->tick, state->count, state->hp);
}
