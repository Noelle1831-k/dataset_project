#include "app.h"

void history_init(History *history) {
    history->len = 0;
}

void history_clear(History *history) {
    history->len = 0;
}

void history_record(History *history, const World *snapshot,
                    const char *action) {
    if (history->len >= MAX_HISTORY) {
        memmove(&history->states[0], &history->states[1],
                (MAX_HISTORY - 1) * sizeof(World));
        memmove(&history->actions[0][0], &history->actions[1][0],
                (MAX_HISTORY - 1) * ACTION_MAX);
        history->len = MAX_HISTORY - 1;
    }
    history->states[history->len] = *snapshot;
    snprintf(history->actions[history->len], ACTION_MAX, "%s", action);
    history->len += 1;
}

int history_replay(History *history, World *state, char *action, size_t cap) {
    if (history->len <= 0) {
        return 0;
    }
    history->len -= 1;
    *state = history->states[history->len];
    snprintf(action, cap, "%s", history->actions[history->len]);
    return 1;
}

int history_size(const History *history) {
    return history->len;
}
