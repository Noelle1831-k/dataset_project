#include "app.h"

void history_init(History *history) {
    history->size = 0;
}

int history_push(History *history, int kind, int athlete_id, int metric,
                 int old_value, const Athlete *snapshot) {
    if (history->size >= HISTORY_CAPACITY) {
        return 0;
    }
    Action *action = &history->actions[history->size];
    action->kind = kind;
    action->athlete_id = athlete_id;
    action->metric = metric;
    action->old_value = old_value;
    if (snapshot != NULL) {
        action->snapshot = *snapshot;
    }
    history->size += 1;
    return 1;
}

int history_pop(History *history, Action *action) {
    if (history->size == 0) {
        return 0;
    }
    history->size -= 1;
    *action = history->actions[history->size];
    return 1;
}

const char *action_name(int kind) {
    if (kind == ACTION_ADD) {
        return "ADD";
    }
    if (kind == ACTION_SET) {
        return "SET";
    }
    return "DEL";
}
