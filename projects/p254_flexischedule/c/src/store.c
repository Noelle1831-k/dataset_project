#include "app.h"

void store_init(Store *store) {
    store->count = 0;
    store->work = 480;
    store->brk = 15;
    store->applied = 0;
    store->limit = MAX_TASKS;
}

int store_size(const Store *store) {
    return store->count;
}

Task *store_find(Store *store, int tid) {
    int i = 0;
    while (i < store->count) {
        if (store->tasks[i].tid == tid) {
            return &store->tasks[i];
        }
        i += 1;
    }
    return NULL;
}

int store_has(const Store *store, int tid) {
    int i = 0;
    while (i < store->count) {
        if (store->tasks[i].tid == tid) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int store_insert(Store *store, const Task *task) {
    if (store_has(store, task->tid)) {
        return 0;
    }
    if (store->count >= store->limit) {
        return 0;
    }
    store->tasks[store->count] = *task;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int tid) {
    int pos = 0;
    while (pos < store->count) {
        if (store->tasks[pos].tid == tid) {
            int i = pos;
            while (i + 1 < store->count) {
                store->tasks[i] = store->tasks[i + 1];
                i += 1;
            }
            store->count -= 1;
            return 1;
        }
        pos += 1;
    }
    return 0;
}

void store_snapshot(const Store *store, Snapshot *snap) {
    snap->work = store->work;
    snap->brk = store->brk;
    snap->count = store->count;
    int i = 0;
    while (i < store->count) {
        snap->tasks[i] = store->tasks[i];
        i += 1;
    }
}

void store_restore(Store *store, const Snapshot *snap) {
    store->work = snap->work;
    store->brk = snap->brk;
    store->count = snap->count;
    int i = 0;
    while (i < snap->count) {
        store->tasks[i] = snap->tasks[i];
        i += 1;
    }
}

int store_ids_sorted(const Store *store, int *ids) {
    int i = 0;
    while (i < store->count) {
        ids[i] = store->tasks[i].tid;
        i += 1;
    }
    int total = store->count;
    for (int a = 1; a < total; a++) {
        int key = ids[a];
        int b = a - 1;
        while (b >= 0 && ids[b] > key) {
            ids[b + 1] = ids[b];
            b -= 1;
        }
        ids[b + 1] = key;
    }
    return total;
}

int store_capacity(const Store *store) {
    return store->work;
}
