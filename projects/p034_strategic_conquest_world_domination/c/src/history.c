#include "app.h"

void history_init(History *history) {
    history->size = 0;
}

void history_clear(History *history) {
    history->size = 0;
}

void history_push(History *history, const Game *game) {
    if (history->size >= MAX_HISTORY) {
        for (int index = 1; index < history->size; index++) {
            history->states[index - 1] = history->states[index];
        }
        history->size -= 1;
    }
    history->states[history->size] = *game;
    history->size += 1;
}

int history_undo(History *history, Game *restored) {
    if (history->size == 0) {
        return 0;
    }
    history->size -= 1;
    *restored = history->states[history->size];
    return 1;
}

int history_discard(History *history) {
    if (history->size == 0) {
        return 0;
    }
    history->size -= 1;
    return 1;
}

int history_size(const History *history) {
    return history->size;
}
