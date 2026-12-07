#include "app.h"

enum {
    KIND_ADD = 0,
    KIND_UPD = 1,
    KIND_DEL = 2
};

void history_init(History *history) {
    history->size = 0;
}

static void history_push(History *history, int kind, const Leg *leg) {
    if (history->size >= HISTORY_CAP) {
        return;
    }
    HistoryEntry *entry = &history->entries[history->size];
    entry->kind = kind;
    entry->leg_id = leg->id;
    entry->snapshot = *leg;
    entry->old_dist = leg->dist;
    entry->old_dur = leg->dur;
    history->size += 1;
}

void history_record_add(History *history, const Leg *leg) {
    history_push(history, KIND_ADD, leg);
}

void history_record_update(History *history, const Leg *leg) {
    history_push(history, KIND_UPD, leg);
}

void history_record_delete(History *history, const Leg *leg) {
    history_push(history, KIND_DEL, leg);
}

bool history_undo(History *history, Store *store, int *out_id) {
    if (history->size <= 0) {
        return false;
    }
    history->size -= 1;
    HistoryEntry *entry = &history->entries[history->size];
    if (entry->kind == KIND_ADD) {
        store_drop(store, entry->leg_id);
    } else if (entry->kind == KIND_UPD) {
        store_touch(store, entry->leg_id, entry->old_dist, entry->old_dur);
    } else if (entry->kind == KIND_DEL) {
        if (store_find(store, entry->leg_id) == NULL) {
            store_restore(store, &entry->snapshot);
        }
    }
    *out_id = entry->leg_id;
    return true;
}
