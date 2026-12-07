#include "app.h"

void store_init(Store *store) {
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

int store_index(const Store *store, int id) {
    int low = 0;
    int high = store->count;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (store->tasks[mid].id < id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (low < store->count && store->tasks[low].id == id) {
        return low;
    }
    return -1;
}

int store_has(const Store *store, int id) {
    return store_index(store, id) >= 0;
}

int store_insert(Store *store, const Task *task) {
    if (store->count >= CAP_TASKS) {
        return 0;
    }
    int low = 0;
    int high = store->count;
    while (low < high) {
        int mid = low + (high - low) / 2;
        if (store->tasks[mid].id < task->id) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    if (low < store->count && store->tasks[low].id == task->id) {
        return 0;
    }
    if (low < store->count) {
        memmove(&store->tasks[low + 1], &store->tasks[low],
                (size_t)(store->count - low) * sizeof(Task));
    }
    store->tasks[low] = *task;
    store->count += 1;
    return 1;
}

int store_replace(Store *store, int index, const Task *task) {
    if (index < 0 || index >= store->count) {
        return 0;
    }
    store->tasks[index] = *task;
    return 1;
}

int store_remove(Store *store, int id) {
    int index = store_index(store, id);
    if (index < 0) {
        return 0;
    }
    if (index < store->count - 1) {
        memmove(&store->tasks[index], &store->tasks[index + 1],
                (size_t)(store->count - index - 1) * sizeof(Task));
    }
    store->count -= 1;
    for (int i = 0; i < store->count; i += 1) {
        Task *task = &store->tasks[i];
        int kept = 0;
        for (int j = 0; j < task->ndeps; j += 1) {
            if (task->deps[j] != id) {
                task->deps[kept] = task->deps[j];
                kept += 1;
            }
        }
        task->ndeps = kept;
    }
    return 1;
}

void store_restore(Store *dst, const Store *src) {
    *dst = *src;
}
