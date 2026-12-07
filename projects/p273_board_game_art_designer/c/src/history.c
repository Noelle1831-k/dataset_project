#include "app.h"

bool history_init(History *history) {
    history->frames = (State *)calloc(MAX_HISTORY, sizeof(State));
    if (history->frames == NULL) {
        history->count = 0;
        history->capacity = 0;
        return false;
    }
    history->count = 0;
    history->capacity = MAX_HISTORY;
    return true;
}

bool history_empty(const History *history) {
    return history->count == 0;
}

int history_size(const History *history) {
    return history->count;
}

void history_push(History *history, const State *snapshot) {
    if (history->capacity <= 0) {
        return;
    }
    if (history->count >= history->capacity) {
        for (int i = 1; i < history->count; ++i) {
            history->frames[i - 1] = history->frames[i];
        }
        history->count -= 1;
    }
    history->frames[history->count] = *snapshot;
    history->count += 1;
}

bool history_pop(History *history, State *out) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    *out = history->frames[history->count];
    return true;
}

void history_free(History *history) {
    free(history->frames);
    history->frames = NULL;
    history->count = 0;
    history->capacity = 0;
}
