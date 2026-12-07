#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_clear(History *history) {
    history->count = 0;
}

void history_record(History *history, Store *store) {
    if (history->count >= HISTORY_LIMIT) {
        for (int i = 1; i < HISTORY_LIMIT; i += 1) {
            history->frames[i - 1] = history->frames[i];
        }
        history->count = HISTORY_LIMIT - 1;
    }
    take_snapshot(store, &history->frames[history->count]);
    history->count += 1;
}

int history_depth(const History *history) {
    return history->count;
}

int history_undo(History *history, Store *store) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    restore_snapshot(store, &history->frames[history->count]);
    return 1;
}

void cmd_undo(Store *store, History *history, char tokens[][TOKEN_MAX],
        int token_count, Result *result) {
    (void)tokens;
    if (token_count != 1) {
        result_add(result, "ERR SYNTAX");
        return;
    }
    if (!history_undo(history, store)) {
        result_add(result, "ERR NO_UNDO");
        return;
    }
    result_add(result, "OK UNDO %d", store->today);
}
