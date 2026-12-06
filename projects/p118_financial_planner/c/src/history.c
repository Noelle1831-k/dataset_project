#include "app.h"

void history_record(History *history, const State *state) {
    if (history->count >= MAX_HISTORY) {
        int index = 1;
        while (index < history->count) {
            history->frames[index - 1] = history->frames[index];
            index++;
        }
        history->count--;
    }
    history->frames[history->count].state = *state;
    history->count++;
}

int history_depth(const History *history) {
    return history->count;
}

int history_undo(History *history, State *state) {
    if (history->count == 0) {
        return 0;
    }
    history->count--;
    *state = history->frames[history->count].state;
    return 1;
}
