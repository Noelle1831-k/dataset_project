#include "app.h"

const char *add_task(Store *store, int tid, const char *name, int priority, int duration, int deadline) {
    Task task;
    if (store_find(store, tid) != NULL) {
        return "EXISTS";
    }
    if (store->count >= MAX_TASKS) {
        return "ARG";
    }
    task.tid = tid;
    strncpy(task.name, name, MAX_NAME + 3);
    task.name[MAX_NAME + 3] = '\0';
    task.priority = priority;
    task.duration = duration;
    task.deadline = deadline;
    task.status = 0;
    task.start = 0;
    task.finish = 0;
    if (!store_add(store, &task)) {
        return "ARG";
    }
    return NULL;
}

const char *update_task(Store *store, int tid, int priority, int duration, int deadline) {
    Task *task = store_find(store, tid);
    if (task == NULL) {
        return "MISSING";
    }
    if (task->status == 2) {
        return "STATE";
    }
    task->priority = priority;
    task->duration = duration;
    task->deadline = deadline;
    task->status = 0;
    task->start = 0;
    task->finish = 0;
    return NULL;
}

const char *done_task(Store *store, int tid, int actual) {
    Task *task = store_find(store, tid);
    bool was_scheduled;
    if (task == NULL) {
        return "MISSING";
    }
    if (task->status == 2) {
        return "STATE";
    }
    was_scheduled = task->status == 1;
    task->status = 2;
    if (was_scheduled) {
        task->finish = task->start + actual;
    } else {
        task->finish = actual;
    }
    return NULL;
}

const char *delete_task(Store *store, int tid) {
    if (!store_remove(store, tid)) {
        return "MISSING";
    }
    return NULL;
}

void schedule_tasks(Store *store, int start, ScheduleResult *result) {
    Task *pending[MAX_TASKS];
    int pending_count = 0;
    int index = 0;
    result->slot_count = 0;
    result->missed = 0;
    result->cursor = start;
    while (index < store->count) {
        if (store->tasks[index].status == 0) {
            pending[pending_count] = &store->tasks[index];
            pending_count += 1;
        }
        index += 1;
    }
    ranking_sort_ptrs(pending, pending_count);
    index = 0;
    while (index < pending_count) {
        Task *task = pending[index];
        int finish = result->cursor + task->duration;
        if (finish <= task->deadline) {
            task->status = 1;
            task->start = result->cursor;
            task->finish = finish;
            result->cursor = finish;
            result->slots[result->slot_count] = *task;
            result->slot_count += 1;
        } else {
            result->missed += 1;
        }
        index += 1;
    }
}
