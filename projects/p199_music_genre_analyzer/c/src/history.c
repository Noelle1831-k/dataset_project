#include "app.h"

void history_init(History *history) {
    history->actions = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_free(History *history) {
    free(history->actions);
    history->actions = NULL;
    history->count = 0;
    history->capacity = 0;
}

static bool history_grow(History *history) {
    int next = history->capacity < 8 ? 8 : history->capacity * 2;
    Action *grown = (Action *)realloc(history->actions,
                                     (size_t)next * sizeof(Action));
    if (grown == NULL) {
        return false;
    }
    history->actions = grown;
    history->capacity = next;
    return true;
}

bool history_record(History *history, const char *op, int track_id,
                    bool has_before, const Track *before) {
    Action *action = NULL;
    if (history->count >= history->capacity && !history_grow(history)) {
        return false;
    }
    if (history->count >= HISTORY_LIMIT) {
        int index = 0;
        for (index = 0; index + 1 < history->count; index += 1) {
            history->actions[index] = history->actions[index + 1];
        }
        history->count -= 1;
    }
    action = &history->actions[history->count];
    strncpy(action->op, op, 7);
    action->op[7] = '\0';
    action->track_id = track_id;
    action->has_before = has_before ? 1 : 0;
    if (before != NULL) {
        action->before = *before;
    } else {
        Track empty = {0, 0, 0, 0, 0, 0};
        action->before = empty;
    }
    history->count += 1;
    return true;
}

bool history_undo(History *history, Store *store, char *op, int *track_id) {
    Action action;
    Track *current = NULL;
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    action = history->actions[history->count];
    if (strcmp(action.op, "ADD") == 0) {
        store_remove(store, action.track_id);
    } else if (strcmp(action.op, "DEL") == 0) {
        store_add(store, &action.before);
    } else {
        current = store_get(store, action.track_id);
        if (current == NULL) {
            if (action.has_before) {
                store_add(store, &action.before);
            }
        } else {
            *current = action.before;
        }
    }
    strncpy(op, action.op, 7);
    op[7] = '\0';
    *track_id = action.track_id;
    return true;
}
