#include "app.h"

const char *add_task(Store *store, int task_id, int deadline, int duration, int priority) {
    if (find_task(store, task_id) >= 0) {
        return "DUPLICATE";
    }
    Task task = {task_id, deadline, duration, priority, 0, 0};
    if (!insert_task(store, &task)) {
        return "CAPACITY";
    }
    record_action(store, "ADD", &task);
    return NULL;
}

const char *update_task(Store *store, int task_id, int deadline, int duration, int priority) {
    int index = find_task(store, task_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    Task *task = &store->tasks[index];
    record_action(store, "UPD", task);
    task->deadline = deadline;
    task->duration = duration;
    task->priority = priority;
    return NULL;
}

const char *delete_task(Store *store, int task_id) {
    int index = find_task(store, task_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    Task task = store->tasks[index];
    record_action(store, "DEL", &task);
    Task removed;
    erase_task_at(store, index, &removed);
    return NULL;
}

const char *complete_task(Store *store, int task_id) {
    int index = find_task(store, task_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    Task *task = &store->tasks[index];
    if (task->done) {
        return "ALREADY_DONE";
    }
    record_action(store, "COMP", task);
    task->done = 1;
    task->progress = 100;
    return NULL;
}
