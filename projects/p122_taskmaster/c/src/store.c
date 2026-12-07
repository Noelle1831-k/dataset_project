#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_size(const Store *store) {
    return store->count;
}

Task *store_find(Store *store, int tid) {
    int index = 0;
    while (index < store->count) {
        if (store->tasks[index].tid == tid) {
            return &store->tasks[index];
        }
        index += 1;
    }
    return NULL;
}

bool store_add(Store *store, const Task *task) {
    if (store->count >= MAX_TASKS || store_find(store, task->tid) != NULL) {
        return false;
    }
    store->tasks[store->count] = *task;
    store->count += 1;
    return true;
}

bool store_remove(Store *store, int tid) {
    int index = 0;
    while (index < store->count) {
        if (store->tasks[index].tid == tid) {
            int move = index;
            while (move + 1 < store->count) {
                store->tasks[move] = store->tasks[move + 1];
                move += 1;
            }
            store->count -= 1;
            return true;
        }
        index += 1;
    }
    return false;
}

void store_snapshot(const Store *store, Task *out, int *count) {
    int index = 0;
    while (index < store->count) {
        out[index] = store->tasks[index];
        index += 1;
    }
    *count = store->count;
}

void store_restore(Store *store, const Task *snapshot, int count) {
    int index = 0;
    while (index < count) {
        store->tasks[index] = snapshot[index];
        index += 1;
    }
    store->count = count;
}
