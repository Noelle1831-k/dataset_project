#include "app.h"

void history_record(History *history, const char *op,
                    const Route *before, const Route *after) {
    if (history->count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < history->count; i += 1) {
            history->actions[i] = history->actions[i + 1];
        }
        history->count -= 1;
    }
    HistoryAction *action = &history->actions[history->count];
    memset(action, 0, sizeof(HistoryAction));
    snprintf(action->op, sizeof(action->op), "%s", op);
    if (before != NULL) {
        action->has_before = 1;
        action->before = *before;
    }
    if (after != NULL) {
        action->has_after = 1;
        action->after = *after;
    }
    history->count += 1;
}

void history_undo(History *history, Store *store) {
    if (history->count == 0) {
        puts("ERR EMPTY_HISTORY");
        return;
    }
    HistoryAction action = history->actions[history->count - 1];
    history->count -= 1;
    if (strcmp(action.op, "ADD") == 0) {
        if (action.has_after) {
            store_remove(store, action.after.rid);
        }
        printf("OK UNDO ADD %d\n", action.after.rid);
        return;
    }
    if (strcmp(action.op, "DEL") == 0) {
        if (action.has_before && store_find(store, action.before.rid) == NULL) {
            store_insert(store, &action.before);
        }
        printf("OK UNDO DEL %d\n", action.before.rid);
        return;
    }
    if (action.has_before) {
        store_insert(store, &action.before);
        printf("OK UNDO UPDATE %d\n", action.before.rid);
        return;
    }
    puts("ERR EMPTY_HISTORY");
}
