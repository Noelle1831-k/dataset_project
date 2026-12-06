#include "app.h"

void restore_state(State *target, const State *source) {
    *target = *source;
}

void remember(History *history, const State *state, const char *action) {
    int index;
    if (history->count >= HISTORY_MAX) {
        for (index = 1; index < HISTORY_MAX; index++) {
            history->entries[index - 1] = history->entries[index];
        }
        history->count = HISTORY_MAX - 1;
    }
    history->entries[history->count].state = *state;
    strncpy(history->entries[history->count].action, action, 15);
    history->entries[history->count].action[15] = '\0';
    history->count++;
}

int history_depth(const History *history) {
    return history->count;
}

const char *peek_action(const History *history) {
    if (history->count == 0) {
        return "";
    }
    return history->entries[history->count - 1].action;
}

int undo(History *history, State *state, char *action) {
    if (history->count <= 0) {
        return 0;
    }
    history->count--;
    *state = history->entries[history->count].state;
    strcpy(action, history->entries[history->count].action);
    return 1;
}
