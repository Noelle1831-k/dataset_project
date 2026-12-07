#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

Task *store_get(Store *store, int tid) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index].tid == tid) {
            return &store->items[index];
        }
    }
    return NULL;
}

int store_add(Store *store, const Task *task) {
    if (store->count >= MAX_TASKS) {
        return 0;
    }
    int position = store->count;
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index].tid > task->tid) {
            position = index;
            break;
        }
    }
    for (int slot = store->count; slot > position; slot -= 1) {
        store->items[slot] = store->items[slot - 1];
    }
    store->items[position] = *task;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int tid) {
    for (int index = 0; index < store->count; index += 1) {
        if (store->items[index].tid == tid) {
            for (int slot = index; slot < store->count - 1; slot += 1) {
                store->items[slot] = store->items[slot + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

long long usage_bps(const Task *task) {
    if (task->budget == 0) {
        return task->elapsed == 0 ? 0 : 10000;
    }
    long long scaled = task->elapsed * 10000 / task->budget;
    if (scaled < 10000) {
        return scaled;
    }
    return 10000;
}
