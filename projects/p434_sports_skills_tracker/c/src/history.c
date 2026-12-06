#include "app.h"

void history_record(Store *store, int existed, const Skill *prev) {
    int i;
    if (store->hist_count >= MAX_HISTORY) {
        for (i = 0; i + 1 < store->hist_count; i++) {
            store->history[i] = store->history[i + 1];
        }
        store->hist_count -= 1;
    }
    store->history[store->hist_count].existed = existed;
    skill_clone(&store->history[store->hist_count].prev, prev);
    store->hist_count += 1;
}

void history_undo(Store *store) {
    Snapshot snap;
    int idx;
    if (store->hist_count == 0) {
        puts("ERR EMPTY");
        return;
    }
    store->hist_count -= 1;
    snap = store->history[store->hist_count];
    if (snap.existed) {
        idx = store_find(store, snap.prev.sid);
        if (idx < 0) {
            store_add(store, &snap.prev);
        } else {
            store->skills[idx] = snap.prev;
        }
    } else {
        idx = store_find(store, snap.prev.sid);
        if (idx >= 0) {
            store_remove_at(store, idx);
        }
    }
    printf("OK UNDO %d\n", store->hist_count);
}
