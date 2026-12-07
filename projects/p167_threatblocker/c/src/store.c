#include "app.h"

void store_init(Store *store) {
    store->current.count = 0;
    store->hist_len = 0;
    store->seq = 0;
}

int store_size(const Store *store) {
    return store->current.count;
}

int store_find(const Store *store, int rid) {
    int index = 0;
    while (index < store->current.count) {
        if (store->current.rules[index].rid == rid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

bool store_insert(Store *store, const Rule *rule) {
    if (store->current.count >= CAPACITY) {
        return false;
    }
    int index = store->current.count;
    while (index > 0 && store->current.rules[index - 1].rid > rule->rid) {
        store->current.rules[index] = store->current.rules[index - 1];
        index -= 1;
    }
    store->current.rules[index] = *rule;
    store->current.count += 1;
    return true;
}

bool store_remove(Store *store, int rid) {
    int found = store_find(store, rid);
    if (found < 0) {
        return false;
    }
    int index = found;
    while (index + 1 < store->current.count) {
        store->current.rules[index] = store->current.rules[index + 1];
        index += 1;
    }
    store->current.count -= 1;
    return true;
}

void store_snapshot(Store *store) {
    if (store->hist_len >= MAX_HISTORY) {
        int index = 0;
        while (index + 1 < store->hist_len) {
            store->history[index] = store->history[index + 1];
            index += 1;
        }
        store->hist_len = MAX_HISTORY - 1;
    }
    store->history[store->hist_len] = store->current;
    store->hist_len += 1;
    store->seq += 1;
}

int store_restore(Store *store) {
    if (store->hist_len <= 0) {
        return -1;
    }
    store->hist_len -= 1;
    store->current = store->history[store->hist_len];
    return store->current.count;
}
