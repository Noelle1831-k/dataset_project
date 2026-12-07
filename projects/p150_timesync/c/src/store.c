// Task container, lookups and half-open interval overlap checks.

#include "app.h"

int task_end(const Task *task) {
    return task->start + task->dur;
}

void store_init(Store *st) {
    st->count = 0;
}

int store_find(const Store *st, int tid) {
    for (int i = 0; i < st->count; i += 1) {
        if (st->tasks[i].tid == tid) {
            return i;
        }
    }
    return -1;
}

Task *store_get(Store *st, int tid) {
    int index = store_find(st, tid);
    if (index < 0) {
        return NULL;
    }
    return &st->tasks[index];
}

bool store_exists(const Store *st, int tid) {
    return store_find(st, tid) >= 0;
}

void store_insert(Store *st, const Task *task) {
    int index = store_find(st, task->tid);
    if (index >= 0) {
        st->tasks[index] = *task;
        return;
    }
    if (st->count < MAX_TASKS) {
        st->tasks[st->count] = *task;
        st->count += 1;
    }
}

bool store_remove(Store *st, int tid, Task *out) {
    int index = store_find(st, tid);
    if (index < 0) {
        return false;
    }
    if (out != NULL) {
        *out = st->tasks[index];
    }
    for (int i = index + 1; i < st->count; i += 1) {
        st->tasks[i - 1] = st->tasks[i];
    }
    st->count -= 1;
    return true;
}

bool store_overlaps(const Store *st, int start, int dur, int ignore_id) {
    int end = start + dur;
    for (int i = 0; i < st->count; i += 1) {
        const Task *task = &st->tasks[i];
        if (task->tid == ignore_id) {
            continue;
        }
        if (start < task_end(task) && task->start < end) {
            return true;
        }
    }
    return false;
}

int store_free_minutes(const Store *st) {
    int used = 0;
    for (int i = 0; i < st->count; i += 1) {
        used += st->tasks[i].dur;
    }
    return DAY_MIN - used;
}
