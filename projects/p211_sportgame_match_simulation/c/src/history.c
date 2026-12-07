#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

int history_count(const History *history) {
    return history->count;
}

bool history_available(const History *history) {
    return history->count > 0;
}

void history_reset(History *history) {
    for (int index = 0; index < history->count; index += 1) {
        free(history->items[index]);
        history->items[index] = NULL;
    }
    history->count = 0;
}

void history_push(History *history, const MatchState *state) {
    if (history_count(history) >= HISTORY_CAP) {
        free(history->items[0]);
        for (int index = 0; index < history->count - 1; index += 1) {
            history->items[index] = history->items[index + 1];
        }
        history->count -= 1;
    }
    MatchState *copy = (MatchState *)malloc(sizeof(MatchState));
    if (copy == NULL) {
        return;
    }
    state_assign(copy, state);
    history->items[history->count] = copy;
    history->count += 1;
}

const char *history_undo(History *history, MatchState *state) {
    if (!state->ready) {
        return "NOINIT";
    }
    if (!history_available(history)) {
        return "UNDO";
    }
    MatchState *saved = history->items[history->count - 1];
    state_assign(state, saved);
    free(saved);
    history->items[history->count - 1] = NULL;
    history->count -= 1;
    return NULL;
}

void history_dispose(History *history) {
    history_reset(history);
}
