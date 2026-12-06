#include "app.h"

void history_init(History *history)
{
    history->depth = 0;
    for (int i = 0; i < HISTORY_LIMIT; i += 1) {
        history->frames[i] = NULL;
        history->counts[i] = 0;
    }
}

void history_free(History *history)
{
    for (int i = 0; i < history->depth; i += 1) {
        free(history->frames[i]);
        history->frames[i] = NULL;
    }
    history->depth = 0;
}

void history_record(History *history, const Store *store)
{
    if (history->depth >= HISTORY_LIMIT) {
        free(history->frames[0]);
        for (int i = 0; i + 1 < HISTORY_LIMIT; i += 1) {
            history->frames[i] = history->frames[i + 1];
            history->counts[i] = history->counts[i + 1];
        }
        history->depth = HISTORY_LIMIT - 1;
    }
    int saved = 0;
    Photo *copy = store_clone(store, &saved);
    history->frames[history->depth] = copy;
    history->counts[history->depth] = saved;
    history->depth += 1;
}

int history_rollback(History *history, Store *store)
{
    if (history->depth == 0) {
        return 0;
    }
    history->depth -= 1;
    int index = history->depth;
    store_assign(store, history->frames[index], history->counts[index]);
    free(history->frames[index]);
    history->frames[index] = NULL;
    history->counts[index] = 0;
    return 1;
}
