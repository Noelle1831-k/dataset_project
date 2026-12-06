#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void action_init(Action *action, const char *kind, int id) {
    memset(action, 0, sizeof(Action));
    copy_text(action->kind, kind);
    action->id = id;
    action->a = 0;
    action->b = 0;
    action->neighbor_count = 0;
}

void history_push(History *history, const Action *action) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->items[0], &history->items[1],
                sizeof(Action) * (MAX_HISTORY - 1));
        history->count = MAX_HISTORY - 1;
    }
    history->items[history->count] = *action;
    history->count += 1;
}

bool history_pop(History *history, Action *out) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    *out = history->items[history->count];
    return true;
}
