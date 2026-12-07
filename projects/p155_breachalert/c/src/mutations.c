#include "app.h"

static void copy_item(Item *dest, int iid, int sev, int risk,
                      const char *asset, const char *state) {
    dest->iid = iid;
    dest->sev = sev;
    dest->risk = risk;
    snprintf(dest->asset, sizeof(dest->asset), "%s", asset);
    snprintf(dest->state, sizeof(dest->state), "%s", state);
}

void do_add(Store *store, History *history, int iid, int sev, int risk,
            const char *asset, const char *state, char *out, size_t out_len) {
    if (store_find(store, iid) >= 0) {
        snprintf(out, out_len, "ERR DUP");
        return;
    }
    Item item;
    copy_item(&item, iid, sev, risk, asset, state);
    if (store_insert(store, &item) != 0) {
        snprintf(out, out_len, "ERR FULL");
        return;
    }
    history_record(history, false, NULL, iid);
    snprintf(out, out_len, "OK ADD %d", iid);
}

void do_update(Store *store, History *history, int iid, int sev, int risk,
               const char *state, char *out, size_t out_len) {
    int idx = store_find(store, iid);
    if (idx < 0) {
        snprintf(out, out_len, "ERR NOTFOUND");
        return;
    }
    history_record(history, true, &store->items[idx], iid);
    store->items[idx].sev = sev;
    store->items[idx].risk = risk;
    snprintf(store->items[idx].state, sizeof(store->items[idx].state), "%s", state);
    snprintf(out, out_len, "OK UPDATE %d", iid);
}

void do_delete(Store *store, History *history, int iid, char *out, size_t out_len) {
    int idx = store_find(store, iid);
    if (idx < 0) {
        snprintf(out, out_len, "ERR NOTFOUND");
        return;
    }
    Item old;
    if (!store_remove_at(store, idx, &old)) {
        snprintf(out, out_len, "ERR NOTFOUND");
        return;
    }
    history_record(history, true, &old, iid);
    snprintf(out, out_len, "OK DEL %d", iid);
}
