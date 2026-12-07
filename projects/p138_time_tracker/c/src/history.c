#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_push(History *history, const Store *snapshot) {
    if (history->count >= HISTORY_DEPTH) {
        for (int index = 0; index < HISTORY_DEPTH - 1; index += 1) {
            history->frames[index] = history->frames[index + 1];
        }
        history->count = HISTORY_DEPTH - 1;
    }
    history->frames[history->count] = *snapshot;
    history->count += 1;
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        printf("ERR EMPTY\n");
        return 0;
    }
    history->count -= 1;
    *store = history->frames[history->count];
    printf("OK UNDO\n");
    return 1;
}
