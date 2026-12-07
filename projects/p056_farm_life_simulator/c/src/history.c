#include "app.h"

void history_push(History *history, const Farm *farm) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->items[0], &history->items[1],
                sizeof(Farm) * (MAX_HISTORY - 1));
        history->count = MAX_HISTORY - 1;
    }
    history->items[history->count] = *farm;
    history->count += 1;
}

bool history_undo(History *history, Farm *farm) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    *farm = history->items[history->count];
    return true;
}

void history_clear(History *history) {
    history->count = 0;
}

int history_depth(const History *history) {
    return history->count;
}
