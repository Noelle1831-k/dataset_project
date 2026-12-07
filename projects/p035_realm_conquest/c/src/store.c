#include "app.h"

void store_init(Store *store) {
    store->active = false;
    store->turn = 0;
    store->count = 0;
    store->hist_count = 0;
}

void store_reset(Store *store) {
    store->active = true;
    store->turn = 0;
    store->count = 0;
    store->hist_count = 0;
}

Realm *store_find(Store *store, int rid) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->realms[i].rid == rid) {
            return &store->realms[i];
        }
    }
    return NULL;
}

bool store_add(Store *store, const Realm *realm) {
    if (store->count >= MAX_REALMS) {
        return false;
    }
    store->realms[store->count] = *realm;
    store->count += 1;
    return true;
}

void store_remember(Store *store) {
    if (store->hist_count >= HISTORY_MAX) {
        for (int i = 1; i < HISTORY_MAX; i += 1) {
            store->history[i - 1] = store->history[i];
        }
        store->hist_count = HISTORY_MAX - 1;
    }
    Snapshot *saved = &store->history[store->hist_count];
    saved->turn = store->turn;
    saved->count = store->count;
    for (int i = 0; i < store->count; i += 1) {
        saved->realms[i] = store->realms[i];
    }
    store->hist_count += 1;
}

bool store_restore(Store *store) {
    if (store->hist_count <= 0) {
        return false;
    }
    store->hist_count -= 1;
    Snapshot *saved = &store->history[store->hist_count];
    store->turn = saved->turn;
    store->count = saved->count;
    for (int i = 0; i < saved->count; i += 1) {
        store->realms[i] = saved->realms[i];
    }
    return true;
}
