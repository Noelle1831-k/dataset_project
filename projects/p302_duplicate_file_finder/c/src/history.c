#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

bool history_record(History *history, int kind, const FileItem *item) {
    if (history->count >= HISTORY_CAP) {
        return false;
    }
    HistoryAction *action = &history->actions[history->count];
    action->kind = kind;
    action->record = *item;
    history->count++;
    return true;
}

bool history_undo(History *history, FileStore *store, int *kind, int *id) {
    if (history->count == 0) {
        return false;
    }
    history->count--;
    HistoryAction action = history->actions[history->count];
    *kind = action.kind;
    *id = action.record.id;
    FileItem scratch;
    if (action.kind == HIST_ADD) {
        store_remove(store, action.record.id, &scratch);
    } else if (action.kind == HIST_DELETE) {
        store_insert(store, &action.record);
    } else if (action.kind == HIST_UPDATE) {
        store_replace(store, &action.record);
    } else {
        return false;
    }
    return true;
}
