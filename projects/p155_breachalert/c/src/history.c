#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

void history_record(History *history, bool existed, const Item *item, int iid) {
    if (history->count >= HISTORY_LIMIT) {
        for (int i = 1; i < HISTORY_LIMIT; i += 1) {
            history->entries[i - 1] = history->entries[i];
        }
        history->count = HISTORY_LIMIT - 1;
    }
    Snapshot *snap = &history->entries[history->count];
    snap->existed = existed;
    snap->iid = iid;
    if (item == NULL) {
        snap->sev = 0;
        snap->risk = 0;
        snap->asset[0] = '\0';
        snap->state[0] = '\0';
    } else {
        snap->sev = item->sev;
        snap->risk = item->risk;
        snprintf(snap->asset, sizeof(snap->asset), "%s", item->asset);
        snprintf(snap->state, sizeof(snap->state), "%s", item->state);
    }
    history->count += 1;
}

void history_undo(History *history, Store *store, char *out, size_t out_len) {
    if (history->count == 0) {
        snprintf(out, out_len, "ERR HISTORY");
        return;
    }
    Snapshot snap = history->entries[history->count - 1];
    history->count -= 1;
    int idx = store_find(store, snap.iid);
    if (idx >= 0) {
        Item removed;
        store_remove_at(store, idx, &removed);
    }
    if (snap.existed) {
        Item item;
        item.iid = snap.iid;
        item.sev = snap.sev;
        item.risk = snap.risk;
        snprintf(item.asset, sizeof(item.asset), "%s", snap.asset);
        snprintf(item.state, sizeof(item.state), "%s", snap.state);
        if (store_insert(store, &item) != 0) {
            snprintf(out, out_len, "ERR FULL");
            return;
        }
    }
    snprintf(out, out_len, "OK UNDO %d", history->count);
}
