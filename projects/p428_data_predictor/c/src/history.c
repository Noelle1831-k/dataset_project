#include "app.h"

static bool history_grow(History *history) {
    if (history->len < history->cap) {
        return true;
    }
    int next = history->cap == 0 ? 16 : history->cap * 2;
    HistoryAction *grown = (HistoryAction *)realloc(
        history->actions, sizeof(HistoryAction) * (size_t)next);
    if (grown == NULL) {
        return false;
    }
    history->actions = grown;
    history->cap = next;
    return true;
}

bool history_init(History *history) {
    history->actions = (HistoryAction *)malloc(sizeof(HistoryAction) * 16);
    history->len = 0;
    history->cap = 16;
    return history->actions != NULL;
}

void history_free(History *history) {
    free(history->actions);
    history->actions = NULL;
    history->len = 0;
    history->cap = 0;
}

bool history_record_add(History *history, int record_id) {
    if (!history_grow(history)) {
        return false;
    }
    HistoryAction *action = &history->actions[history->len];
    action->kind = 0;
    action->id = record_id;
    action->old_row.id = record_id;
    action->old_row.x1 = 0;
    action->old_row.x2 = 0;
    action->old_row.y = 0;
    history->len += 1;
    return true;
}

bool history_record_update(History *history, const Row *old_row) {
    if (!history_grow(history)) {
        return false;
    }
    HistoryAction *action = &history->actions[history->len];
    action->kind = 1;
    action->id = old_row->id;
    action->old_row = *old_row;
    history->len += 1;
    return true;
}

bool history_record_delete(History *history, const Row *old_row) {
    if (!history_grow(history)) {
        return false;
    }
    HistoryAction *action = &history->actions[history->len];
    action->kind = 2;
    action->id = old_row->id;
    action->old_row = *old_row;
    history->len += 1;
    return true;
}

const char *history_undo(Store *store, History *history) {
    if (history->len == 0) {
        return "ERR HISTORY";
    }
    history->len -= 1;
    HistoryAction action = history->actions[history->len];
    if (action.kind == 0) {
        return store_remove(store, action.id) ? "OK" : "ERR STATE";
    }
    if (action.kind == 1) {
        return store_replace(store, &action.old_row) ? "OK" : "ERR STATE";
    }
    if (action.kind == 2) {
        return store_add(store, &action.old_row) ? "OK" : "ERR STATE";
    }
    return "ERR STATE";
}
