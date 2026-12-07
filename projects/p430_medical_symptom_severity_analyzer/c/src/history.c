#include "app.h"

const char *kind_name(int kind) {
    if (kind == KIND_LOG) {
        return "LOG";
    }
    if (kind == KIND_UPDATE) {
        return "UPDATE";
    }
    if (kind == KIND_DELETE) {
        return "DELETE";
    }
    return "UNKNOWN";
}

void history_record(History *history, int kind, const Record *rec) {
    if (history->size >= MAX_ACTIONS) {
        return;
    }
    Action *action = &history->actions[history->size];
    action->kind = kind;
    action->rec = *rec;
    history->size += 1;
}

UndoResult history_undo(History *history, Store *store) {
    UndoResult result;
    result.ok = false;
    result.error = NULL;
    result.kind = 0;
    result.id = 0;
    if (history->size <= 0) {
        result.error = "EMPTY_HISTORY";
        return result;
    }
    Action action = history->actions[history->size - 1];
    if (action.kind == KIND_LOG) {
        if (!store_remove_id(store, action.rec.id)) {
            history->size -= 1;
            result.error = "NOTFOUND";
            return result;
        }
        history->size -= 1;
        result.ok = true;
        result.kind = KIND_LOG;
        result.id = action.rec.id;
        return result;
    }
    if (action.kind == KIND_UPDATE) {
        if (!store_replace(store, &action.rec)) {
            history->size -= 1;
            result.error = "NOTFOUND";
            return result;
        }
        history->size -= 1;
        result.ok = true;
        result.kind = KIND_UPDATE;
        result.id = action.rec.id;
        return result;
    }
    if (action.kind == KIND_DELETE) {
        if (!store_restore(store, &action.rec)) {
            result.error = "CONFLICT";
            return result;
        }
        history->size -= 1;
        result.ok = true;
        result.kind = KIND_DELETE;
        result.id = action.rec.id;
        return result;
    }
    history->size -= 1;
    result.error = "SYNTAX";
    return result;
}
