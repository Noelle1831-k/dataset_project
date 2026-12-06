#include "app.h"

void history_reset(History *history) {
    history->count = 0;
    history->head = 0;
}

void history_push(History *history, const GameState *state) {
    int slot;
    if (history->count < MAX_HISTORY) {
        slot = (history->head + history->count) % MAX_HISTORY;
        history->count += 1;
    } else {
        slot = history->head;
        history->head = (history->head + 1) % MAX_HISTORY;
    }
    history->states[slot] = *state;
}

int history_undo(History *history, GameState *state) {
    if (history->count <= 0) {
        return 0;
    }
    int slot = (history->head + history->count - 1) % MAX_HISTORY;
    *state = history->states[slot];
    history->count -= 1;
    return 1;
}
