#include "app.h"

static char RESULT[128];

void history_push(History *history, const Snapshot *snap) {
    if (history->count >= MAX_HISTORY) {
        for (int index = 1; index < history->count; index += 1) {
            history->frames[index - 1] = history->frames[index];
        }
        history->count -= 1;
    }
    history->frames[history->count] = *snap;
    history->count += 1;
    history->recorded += 1;
}

const char *history_undo(History *history, Store *store, ll steps) {
    if (steps < 1) {
        return "ERR ARG";
    }
    if (history->count == 0) {
        return "ERR EMPTY";
    }
    ll applied = 0;
    while (applied < steps && history->count > 0) {
        history->count -= 1;
        store_restore(store, &history->frames[history->count]);
        applied += 1;
    }
    snprintf(RESULT, sizeof(RESULT), "OK UNDO %lld %d", applied, history->count);
    return RESULT;
}

int history_depth(const History *history) {
    return history->count;
}

ll history_total(const History *history) {
    return history->recorded;
}
