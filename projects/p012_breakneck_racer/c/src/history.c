#include "app.h"

void history_init(History *history) {
    history->depth = 0;
}

void history_clear(History *history) {
    history->depth = 0;
}

void history_push(History *history, const Store *store) {
    if (history->depth >= STACK_LIMIT) {
        int i = 0;
        while (i < STACK_LIMIT - 1) {
            memcpy(&history->stack[i], &history->stack[i + 1], sizeof(Store));
            i += 1;
        }
        history->depth = STACK_LIMIT - 1;
    }
    memcpy(&history->stack[history->depth], store, sizeof(Store));
    history->depth += 1;
}

int history_depth(const History *history) {
    return history->depth;
}

int history_undo(History *history, Store *store, int want) {
    int done = 0;
    while (done < want && history->depth > 0) {
        history->depth -= 1;
        memcpy(store, &history->stack[history->depth], sizeof(Store));
        done += 1;
    }
    return done;
}
