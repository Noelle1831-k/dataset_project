#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, ActionType action,
                    const Task *before, const char *task_id) {
    HistoryEntry *entry = NULL;
    int index = 0;
    if (history->count >= MAX_HISTORY) {
        while (index + 1 < history->count) {
            history->entries[index] = history->entries[index + 1];
            index += 1;
        }
        history->count -= 1;
    }
    entry = &history->entries[history->count];
    entry->action = action;
    copy_text(entry->task_id, sizeof(entry->task_id), task_id);
    entry->has_before = before != NULL;
    if (before != NULL) {
        entry->before = *before;
    } else {
        memset(&entry->before, 0, sizeof(entry->before));
    }
    history->count += 1;
}

static const char *action_name(ActionType action) {
    if (action == ACTION_ADD) {
        return "ADD";
    }
    if (action == ACTION_UPDATE) {
        return "UPDATE";
    }
    if (action == ACTION_DEL) {
        return "DEL";
    }
    return "PROGRESS";
}

void history_undo(History *history, Store *store, char **parts, int nparts) {
    HistoryEntry entry;
    if (nparts != 1) {
        printf("ERR ARGS\n");
        return;
    }
    if (history->count == 0) {
        printf("ERR NO_HISTORY\n");
        return;
    }
    (void)parts;
    history->count -= 1;
    entry = history->entries[history->count];
    if (entry.action == ACTION_ADD) {
        store_remove(store, entry.task_id);
    } else if (entry.has_before) {
        store_insert(store, &entry.before);
    }
    printf("OK UNDO %s %s\n", action_name(entry.action), entry.task_id);
}
