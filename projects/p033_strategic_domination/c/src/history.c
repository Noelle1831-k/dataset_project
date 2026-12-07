#include "app.h"

void clear_history(History *history) {
    history->size = 0;
}

void record_history(History *history, const GameState *state) {
    if (history->size >= MAX_HISTORY) {
        for (int index = 1; index < MAX_HISTORY; ++index) {
            history->frames[index - 1] = history->frames[index];
        }
        history->size = MAX_HISTORY - 1;
    }
    history->frames[history->size] = *state;
    history->size += 1;
}

int undo_history(History *history, GameState *state) {
    if (history->size <= 0) {
        return 0;
    }
    history->size -= 1;
    *state = history->frames[history->size];
    return 1;
}
