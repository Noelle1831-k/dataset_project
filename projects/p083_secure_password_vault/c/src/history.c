#include "app.h"

void history_init(History *history) {
    memset(history, 0, sizeof(History));
    history->count = 0;
}

void history_push(History *history, const char *kind, int eid, const Entry *snapshot, int has_snapshot) {
    Action *action;
    if (history->count >= HISTORY_LIMIT) {
        memmove(&history->actions[0], &history->actions[1],
                sizeof(Action) * (HISTORY_LIMIT - 1));
        history->count = HISTORY_LIMIT - 1;
    }
    action = &history->actions[history->count];
    memset(action, 0, sizeof(Action));
    strcpy(action->kind, kind);
    action->eid = eid;
    action->has_snapshot = has_snapshot;
    if (has_snapshot && snapshot != NULL) {
        action->snapshot = *snapshot;
    }
    history->count += 1;
}

int history_pop(History *history, Action *out) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->actions[history->count];
    return 1;
}

void undo_last(Store *store, History *history) {
    Action action;
    Entry discarded;
    if (!history_pop(history, &action)) {
        printf("ERR NOHIST\n");
        return;
    }
    if (strcmp(action.kind, "ADD") == 0) {
        store_drop_entry(store, action.eid, &discarded);
    } else if (strcmp(action.kind, "DEL") == 0) {
        if (action.has_snapshot) {
            store_restore_entry(store, &action.snapshot);
        }
    } else {
        Entry *entry = store_find_entry(store, action.eid);
        if (entry == NULL) {
            printf("ERR NOID\n");
            return;
        }
        strcpy(entry->password, action.snapshot.password);
        entry->score = action.snapshot.score;
        entry->grade = action.snapshot.grade;
    }
    printf("OK UNDO %s %d\n", action.kind, action.eid);
}
