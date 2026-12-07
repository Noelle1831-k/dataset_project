#include "app.h"

void task_init(Task *task, int tid, int deadline, int priority, int effort) {
    task->tid = tid;
    task->deadline = deadline;
    task->priority = priority;
    task->effort = effort;
    task->progress = 0;
    task->done_day = -1;
}

const char *task_status(const Task *task, int today) {
    if (task->done_day >= 0) {
        return "DONE";
    }
    if (task->deadline < today) {
        return "OVERDUE";
    }
    return "OPEN";
}

void store_init(Store *store, int today) {
    store->today = today;
    store->count = 0;
}

void store_reset(Store *store, int today) {
    store->today = today;
    store->count = 0;
}

int store_count(const Store *store) {
    return store->count;
}

Task *store_get(Store *store, int tid) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->tasks[i].tid == tid) {
            return &store->tasks[i];
        }
    }
    return NULL;
}

int store_insert(Store *store, const Task *task) {
    if (store->count >= MAX_TASKS) {
        return 0;
    }
    store->tasks[store->count] = *task;
    store->count += 1;
    return 1;
}

int store_remove(Store *store, int tid) {
    for (int i = 0; i < store->count; i += 1) {
        if (store->tasks[i].tid == tid) {
            for (int j = i + 1; j < store->count; j += 1) {
                store->tasks[j - 1] = store->tasks[j];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

static int compare_tid(const void *left, const void *right) {
    const Task *a = (const Task *)left;
    const Task *b = (const Task *)right;
    return a->tid - b->tid;
}

void store_ordered(const Store *store, Task *out) {
    for (int i = 0; i < store->count; i += 1) {
        out[i] = store->tasks[i];
    }
    qsort(out, (size_t)store->count, sizeof(Task), compare_tid);
}

void take_snapshot(const Store *store, StoreSnapshot *snap) {
    snap->today = store->today;
    snap->count = store->count;
    for (int i = 0; i < store->count; i += 1) {
        snap->tasks[i] = store->tasks[i];
    }
}

void restore_snapshot(Store *store, const StoreSnapshot *snap) {
    store->today = snap->today;
    store->count = snap->count;
    for (int i = 0; i < snap->count; i += 1) {
        store->tasks[i] = snap->tasks[i];
    }
}
