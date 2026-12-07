#include "app.h"

void init_history(History *history) {
    history->count = 0;
}

void record_action(History *history, ActionKind kind, const char *id, int field,
                   ll old_value, const Item *snapshot) {
    if (history->count >= MAX_HISTORY) {
        return;
    }
    Action *action = &history->actions[history->count];
    action->kind = kind;
    strncpy(action->id, id, ID_LENGTH);
    action->id[ID_LENGTH] = '\0';
    action->field = field;
    action->old_value = old_value;
    action->has_snapshot = 0;
    if (snapshot != NULL) {
        action->has_snapshot = 1;
        action->snapshot = *snapshot;
    }
    history->count++;
}

void cmd_undo(Store *store, History *history, char *args[], int nargs, char *out, int cap) {
    if (nargs != 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (history->count == 0) {
        snprintf(out, (size_t)cap, "ERR NO_UNDO");
        return;
    }
    history->count--;
    Action *action = &history->actions[history->count];
    if (action->kind == ACTION_ADD) {
        if (!remove_item(store, action->id)) {
            snprintf(out, (size_t)cap, "ERR NOT_FOUND");
            return;
        }
        snprintf(out, (size_t)cap, "OK UNDO ADD %s", action->id);
        return;
    }
    if (action->kind == ACTION_SET) {
        Item *item = find_item(store, action->id);
        if (item == NULL) {
            snprintf(out, (size_t)cap, "ERR NOT_FOUND");
            return;
        }
        set_field(item, action->field, action->old_value);
        snprintf(out, (size_t)cap, "OK UNDO SET %s", action->id);
        return;
    }
    if (action->kind == ACTION_DEL) {
        if (action->has_snapshot == 0) {
            snprintf(out, (size_t)cap, "ERR NOT_FOUND");
            return;
        }
        if (restore_item(store, &action->snapshot) == NULL) {
            snprintf(out, (size_t)cap, "ERR EXISTS");
            return;
        }
        snprintf(out, (size_t)cap, "OK UNDO DEL %s", action->id);
        return;
    }
    snprintf(out, (size_t)cap, "ERR NO_UNDO");
}
