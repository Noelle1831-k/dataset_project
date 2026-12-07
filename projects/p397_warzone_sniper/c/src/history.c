#include "app.h"

void history_clear(History *history) {
    history->count = 0;
}

void history_record(History *history, const State *state) {
    if (history->count >= MAX_HISTORY) {
        int index = 0;
        while (index < history->count - 1) {
            history->snapshots[index] = history->snapshots[index + 1];
            index += 1;
        }
        history->count -= 1;
    }
    history->snapshots[history->count] = *state;
    history->count += 1;
}

int history_depth(const History *history) {
    return history->count;
}

int history_restore(History *history, State *state, int steps) {
    if (steps < 1 || steps > history->count) {
        return 0;
    }
    int count = 0;
    while (count < steps) {
        history->count -= 1;
        *state = history->snapshots[history->count];
        count += 1;
    }
    return 1;
}
