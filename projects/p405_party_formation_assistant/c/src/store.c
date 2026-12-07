#include "app.h"

void store_reset(Store *store) {
    store->count = 0;
    store->party_size = 0;
}

int store_find(const Store *store, int id) {
    int i = 0;
    while (i < store->count) {
        if (store->roster[i].id == id) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Character *store_get(Store *store, int id) {
    int index = store_find(store, id);
    if (index < 0) {
        return NULL;
    }
    return &store->roster[index];
}

int store_insert(Store *store, const Character *ch) {
    if (store->count >= MAX_ROSTER) {
        return 0;
    }
    store->roster[store->count] = *ch;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int id) {
    int index = store_find(store, id);
    int i = 0;
    if (index < 0) {
        return 0;
    }
    while (index + 1 < store->count) {
        store->roster[index] = store->roster[index + 1];
        index += 1;
    }
    store->count -= 1;
    while (i < store->party_size) {
        if (store->party[i] == id) {
            while (i + 1 < store->party_size) {
                store->party[i] = store->party[i + 1];
                i += 1;
            }
            store->party_size -= 1;
            break;
        }
        i += 1;
    }
    return 1;
}

static int compare_ids(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int store_party_sorted(const Store *store, int *ids, int max_ids) {
    int i = 0;
    int n = store->party_size;
    if (n > max_ids) {
        n = max_ids;
    }
    while (i < n) {
        ids[i] = store->party[i];
        i += 1;
    }
    qsort(ids, (size_t)n, sizeof(int), compare_ids);
    return n;
}

void store_snapshot(const Store *store, Snapshot *snap) {
    snap->count = store->count;
    snap->party_size = store->party_size;
    memcpy(snap->roster, store->roster, sizeof(Character) * (size_t)store->count);
    memcpy(snap->party, store->party, sizeof(int) * (size_t)store->party_size);
}

void store_restore(Store *store, const Snapshot *snap) {
    store->count = snap->count;
    store->party_size = snap->party_size;
    memcpy(store->roster, snap->roster, sizeof(Character) * (size_t)snap->count);
    memcpy(store->party, snap->party, sizeof(int) * (size_t)snap->party_size);
}
