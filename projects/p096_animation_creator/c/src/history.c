#include "app.h"

void history_record(History *history, const UndoAction *action) {
    int i = 0;
    if (history->count >= MAX_HISTORY) {
        for (i = 0; i + 1 < history->count; i++) {
            history->actions[i] = history->actions[i + 1];
        }
        history->count--;
    }
    history->actions[history->count] = *action;
    history->count++;
}

void history_undo(Store *store, History *history) {
    UndoAction action;
    Track *track = NULL;
    Track discarded;
    if (history->count == 0) {
        printf("ERR EMPTYHIST\n");
        return;
    }
    action = history->actions[history->count - 1];
    history->count--;
    if (action.op == 0) {
        memset(&discarded, 0, sizeof(Track));
        store_remove_at(store, store_find_index(store, action.id), &discarded);
        printf("OK UNDO def\n");
        return;
    }
    if (action.op == 1) {
        track = store_find(store, action.id);
        if (track != NULL) {
            key_remove(track, action.frame);
        }
        printf("OK UNDO key\n");
        return;
    }
    if (action.op == 2) {
        if (store_find_index(store, action.snapshot.id) < 0) {
            store_add(store, &action.snapshot);
        }
        printf("OK UNDO del\n");
        return;
    }
    printf("ERR CMD\n");
}
