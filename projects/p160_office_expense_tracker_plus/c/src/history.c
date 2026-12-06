#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push(History *history, const UndoRecord *record) {
    if (history->count >= MAX_HISTORY) {
        int index = 0;
        while (index + 1 < history->count) {
            history->records[index] = history->records[index + 1];
            index += 1;
        }
        history->count = MAX_HISTORY - 1;
    }
    history->records[history->count] = *record;
    history->count += 1;
}

const UndoRecord *history_peek(const History *history) {
    if (history->count <= 0) {
        return NULL;
    }
    return &history->records[history->count - 1];
}

void history_pop(History *history) {
    if (history->count > 0) {
        history->count -= 1;
    }
}

int history_depth(const History *history) {
    return history->count;
}

int history_empty(const History *history) {
    return history->count == 0;
}

void history_clear(History *history) {
    history->count = 0;
}
