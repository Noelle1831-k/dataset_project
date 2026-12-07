#include "app.h"

void history_reset(History *history) {
    history->count = 0;
}

void history_record(History *history, const GameState *state) {
    if (history->count >= HISTORY_LIMIT) {
        memmove(&history->snapshots[0], &history->snapshots[1],
                sizeof(GameState) * (HISTORY_LIMIT - 1));
        history->count = HISTORY_LIMIT - 1;
    }
    history->snapshots[history->count] = *state;
    history->count += 1;
}

int history_undo(History *history, int steps, GameState *restored) {
    if (steps < 1 || steps > history->count) {
        return 0;
    }
    int count = 0;
    while (count < steps) {
        *restored = history->snapshots[history->count - 1];
        history->count -= 1;
        count += 1;
    }
    return 1;
}
