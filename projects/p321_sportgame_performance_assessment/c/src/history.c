#include "app.h"

void history_push(Store *store, const UndoAction *action) {
    if (store->history_count >= store->history_capacity) {
        int next = store->history_capacity == 0 ? 32 : store->history_capacity * 2;
        UndoAction *grown = (UndoAction *)realloc(store->history, (size_t)next * sizeof(UndoAction));
        if (grown == NULL) {
            return;
        }
        store->history = grown;
        store->history_capacity = next;
    }
    store->history[store->history_count] = *action;
    store->history_count += 1;
}

void history_undo(Store *store, char *out, size_t cap) {
    if (store->history_count == 0) {
        snprintf(out, cap, "ERR NO_UNDO");
        return;
    }
    store->history_count -= 1;
    UndoAction action = store->history[store->history_count];
    if (strcmp(action.kind, "ADD") == 0) {
        for (int idx = 0; idx < store->athlete_count; idx += 1) {
            if (strcmp(store->athletes[idx].ath_id, action.ath_id) == 0) {
                for (int move = idx; move + 1 < store->athlete_count; move += 1) {
                    store->athletes[move] = store->athletes[move + 1];
                }
                store->athlete_count -= 1;
                break;
            }
        }
        snprintf(out, cap, "OK UNDO ADD %s", action.ath_id);
        return;
    }
    if (strcmp(action.kind, "RECORD") == 0) {
        store_detach_record(store, action.rid);
        snprintf(out, cap, "OK UNDO RECORD %d", action.rid);
        return;
    }
    if (strcmp(action.kind, "EDIT") == 0) {
        Record *record = store_find_record(store, action.rid);
        if (record != NULL) {
            record->goals = action.prev_goals;
            record->assists = action.prev_assists;
            record->minutes = action.prev_minutes;
            record->shots = action.prev_shots;
        }
        snprintf(out, cap, "OK UNDO EDIT %d", action.rid);
        return;
    }
    if (strcmp(action.kind, "DEL") == 0) {
        store_attach_record(store, &action.snap);
        snprintf(out, cap, "OK UNDO DEL %d", action.rid);
        return;
    }
    snprintf(out, cap, "ERR NO_UNDO");
}

void history_free(Store *store) {
    free(store->history);
    store->history = NULL;
    store->history_count = 0;
    store->history_capacity = 0;
}
