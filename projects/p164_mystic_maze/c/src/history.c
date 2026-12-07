#include "app.h"

void push_history(History *hist, const GameState *state) {
    if (hist->count >= MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; ++i) {
            hist->slots[i - 1] = hist->slots[i];
        }
        hist->count = MAX_HISTORY - 1;
    }
    hist->slots[hist->count] = *state;
    hist->count += 1;
}

int rollback(History *hist, GameState *state, int count) {
    int applied = 0;
    if (count < 1) {
        return 0;
    }
    if (count > hist->count) {
        count = hist->count;
    }
    while (applied < count && hist->count > 0) {
        hist->count -= 1;
        *state = hist->slots[hist->count];
        applied += 1;
    }
    return applied;
}
