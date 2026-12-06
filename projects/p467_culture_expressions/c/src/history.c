#include "app.h"

void history_record(History *history, const char *op, const Record *before, const Record *after) {
    if (history->count >= MAX_HISTORY) {
        memmove(
            &history->actions[0],
            &history->actions[1],
            (size_t)(history->count - 1) * sizeof(Action));
        history->count -= 1;
    }
    Action *action = &history->actions[history->count];
    memset(action, 0, sizeof(Action));
    snprintf(action->op, sizeof(action->op), "%s", op);
    action->has_before = before != NULL;
    action->has_after = after != NULL;
    if (action->has_before) {
        action->before = *before;
    }
    if (action->has_after) {
        action->after = *after;
    }
    history->count += 1;
}

bool history_undo(History *history, Store *store, char *op, size_t op_size, char *ident, size_t id_size) {
    if (history->count == 0) {
        return false;
    }
    Action action = history->actions[history->count - 1];
    history->count -= 1;
    if (strcmp(action.op, "add") == 0) {
        store_remove(store, action.after.id);
    } else if (strcmp(action.op, "remove") == 0) {
        store_add(store, &action.before);
    } else {
        store_replace(store, &action.before);
    }
    snprintf(op, op_size, "%s", action.op);
    if (action.has_before) {
        snprintf(ident, id_size, "%s", action.before.id);
    } else {
        snprintf(ident, id_size, "%s", action.after.id);
    }
    return true;
}
