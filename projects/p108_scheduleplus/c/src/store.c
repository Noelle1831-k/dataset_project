#include "app.h"

void store_init(TaskStore *store) {
    store->count = 0;
    store->seq = 0;
}

int store_find(const TaskStore *store, const char *id) {
    int i = 0;
    while (i < store->count) {
        if (strcmp(store->tasks[i].id, id) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

Task *store_get(TaskStore *store, const char *id) {
    int idx = store_find(store, id);
    if (idx < 0) {
        return NULL;
    }
    return &store->tasks[idx];
}

void store_put(TaskStore *store, const Task *task) {
    int idx = store_find(store, task->id);
    if (idx >= 0) {
        store->tasks[idx] = *task;
    } else if (store->count < MAX_TASKS) {
        store->tasks[store->count] = *task;
        store->count += 1;
    }
    store->seq += 1;
}

bool store_remove(TaskStore *store, const char *id) {
    int idx = store_find(store, id);
    if (idx < 0) {
        return false;
    }
    int j = idx;
    while (j + 1 < store->count) {
        store->tasks[j] = store->tasks[j + 1];
        j += 1;
    }
    store->count -= 1;
    store->seq += 1;
    return true;
}
