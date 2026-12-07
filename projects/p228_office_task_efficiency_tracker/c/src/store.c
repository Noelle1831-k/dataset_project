#include "app.h"

static void copy_field(char *dest, const char *src, size_t size)
{
    strncpy(dest, src, size - 1);
    dest[size - 1] = '\0';
}

void task_init(Task *task, const char *tid, const char *name,
               const char *category, int deadline, int estimate)
{
    copy_field(task->tid, tid, sizeof(task->tid));
    copy_field(task->name, name, sizeof(task->name));
    copy_field(task->category, category, sizeof(task->category));
    task->deadline = deadline;
    task->estimate = estimate;
    task->spent = 0;
    copy_field(task->status, STATUS_OPEN, sizeof(task->status));
    task->done_day = NO_DAY;
}

bool task_finished(const Task *task)
{
    return strcmp(task->status, STATUS_DONE) == 0;
}

bool task_overdue(const Task *task)
{
    if (!task_finished(task)) {
        return false;
    }
    return task->done_day > task->deadline;
}

void store_init(Store *store)
{
    store->count = 0;
    store->index_count = 0;
}

int store_size(const Store *store)
{
    return store->count;
}

int store_lookup(Store *store, const char *tid)
{
    int i = 0;
    while (i < store->index_count) {
        if (strcmp(store->index[i].tid, tid) == 0) {
            return store->index[i].pos;
        }
        i += 1;
    }
    return -1;
}

void store_rebuild_index(Store *store)
{
    int i = 0;
    store->index_count = 0;
    while (i < store->count) {
        copy_field(store->index[i].tid, store->tasks[i].tid,
                   sizeof(store->index[i].tid));
        store->index[i].pos = i;
        store->index_count += 1;
        i += 1;
    }
}

Task *store_find(Store *store, const char *tid)
{
    int pos = store_lookup(store, tid);
    if (pos < 0 || pos >= store->count) {
        return NULL;
    }
    return &store->tasks[pos];
}

bool store_has(Store *store, const char *tid)
{
    return store_lookup(store, tid) >= 0;
}

bool store_insert(Store *store, const Task *task)
{
    if (store->count >= MAX_TASKS || store->index_count >= MAX_INDEX) {
        return false;
    }
    if (store_has(store, task->tid)) {
        return false;
    }
    store->tasks[store->count] = *task;
    copy_field(store->index[store->index_count].tid, task->tid,
               sizeof(store->index[store->index_count].tid));
    store->index[store->index_count].pos = store->count;
    store->index_count += 1;
    store->count += 1;
    return true;
}

int store_remove(Store *store, const char *tid)
{
    int pos = store_lookup(store, tid);
    int i = 0;
    if (pos < 0) {
        return 0;
    }
    if (pos >= store->count) {
        return -1;
    }
    i = pos;
    while (i + 1 < store->count) {
        store->tasks[i] = store->tasks[i + 1];
        i += 1;
    }
    store->count -= 1;
    i = pos;
    while (i < store->count) {
        int slot = 0;
        while (slot < store->index_count) {
            if (strcmp(store->index[slot].tid, store->tasks[i].tid) == 0) {
                store->index[slot].pos = i;
                break;
            }
            slot += 1;
        }
        i += 1;
    }
    return 1;
}

void store_status_counts(Store *store, int *open_count,
                         int *active_count, int *done_count)
{
    int i = 0;
    *open_count = 0;
    *active_count = 0;
    *done_count = 0;
    while (i < store->count) {
        if (strcmp(store->tasks[i].status, STATUS_OPEN) == 0) {
            *open_count += 1;
        } else if (strcmp(store->tasks[i].status, STATUS_ACTIVE) == 0) {
            *active_count += 1;
        } else if (strcmp(store->tasks[i].status, STATUS_DONE) == 0) {
            *done_count += 1;
        }
        i += 1;
    }
}
