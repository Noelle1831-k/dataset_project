#include "app.h"

Action make_action(const char *op, int id, int amount, int units) {
    Action action;
    memset(&action, 0, sizeof(action));
    size_t n = strlen(op);
    if (n >= sizeof(action.op)) {
        n = sizeof(action.op) - 1;
    }
    memcpy(action.op, op, n);
    action.op[n] = '\0';
    action.id = id;
    action.amount = amount;
    action.units = units;
    return action;
}

void history_init(History *history) {
    history->size = 0;
    history->replays = 0;
}

void history_push(History *history, Action action) {
    if (history->size >= MAX_HISTORY) {
        memmove(&history->items[0], &history->items[1],
                sizeof(Action) * (size_t)(MAX_HISTORY - 1));
        history->size = MAX_HISTORY - 1;
    }
    history->items[history->size] = action;
    history->size += 1;
}

bool history_pop(History *history, Action *out) {
    if (history->size <= 0) {
        return false;
    }
    history->size -= 1;
    *out = history->items[history->size];
    return true;
}

const char *apply_inverse(Store *store, const Action *action) {
    if (strcmp(action->op, "ADD") == 0) {
        if (!store_has(store, action->id)) {
            return action->op;
        }
        store_remove(store, action->id, NULL);
    } else if (strcmp(action->op, "UPDATE") == 0) {
        if (store_has(store, action->id)) {
            store_replace(store, action->id, action->amount, action->units);
        }
    } else if (strcmp(action->op, "DEL") == 0) {
        if (!store_has(store, action->id)) {
            store_insert(store, make_record(action->id, action->rec.rep,
                                            action->rec.region, action->rec.amount,
                                            action->rec.units));
        }
    } else {
        return "NONE";
    }
    return action->op;
}
