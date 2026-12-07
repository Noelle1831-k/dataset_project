#include "app.h"

int store_find(const Store *store, const char *aid) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].aid, aid) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

bool store_put(Store *store, const Alert *alert) {
    int existing = store_find(store, alert->aid);
    if (existing >= 0) {
        store->items[existing] = *alert;
        return true;
    }
    if (store->count >= STORE_CAPACITY) {
        return false;
    }
    store->items[store->count] = *alert;
    store->count += 1;
    return true;
}

bool store_remove_at(Store *store, int index) {
    if (index < 0 || index >= store->count) {
        return false;
    }
    int i = index;
    while (i + 1 < store->count) {
        store->items[i] = store->items[i + 1];
        i += 1;
    }
    store->count -= 1;
    return true;
}

bool store_is_full(const Store *store) {
    return store->count >= STORE_CAPACITY;
}

int store_sorted(const Store *store, Alert *out) {
    int n = store->count;
    int i = 0;
    while (i < n) {
        out[i] = store->items[i];
        i += 1;
    }
    int a = 0;
    while (a < n) {
        int b = a + 1;
        while (b < n) {
            if (strcmp(out[b].aid, out[a].aid) < 0) {
                Alert tmp = out[a];
                out[a] = out[b];
                out[b] = tmp;
            }
            b += 1;
        }
        a += 1;
    }
    return n;
}

int store_active(const Store *store, Alert *out) {
    int n = 0;
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->items[i].status, "ACTIVE") == 0) {
            out[n] = store->items[i];
            n += 1;
        }
        i += 1;
    }
    int a = 0;
    while (a < n) {
        int b = a + 1;
        while (b < n) {
            if (strcmp(out[b].aid, out[a].aid) < 0) {
                Alert tmp = out[a];
                out[a] = out[b];
                out[b] = tmp;
            }
            b += 1;
        }
        a += 1;
    }
    return n;
}
