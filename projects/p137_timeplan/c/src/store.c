#include "app.h"

int find_task(const Store *store, int task_id) {
    int low = 0;
    int high = store->task_count - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        const Task *current = &store->tasks[middle];
        if (current->id == task_id) {
            return middle;
        }
        if (current->id < task_id) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

int insert_task(Store *store, const Task *task) {
    if (store->task_count >= MAX_TASKS) {
        return 0;
    }
    int position = 0;
    while (position < store->task_count && store->tasks[position].id < task->id) {
        position += 1;
    }
    int index = store->task_count;
    while (index > position) {
        store->tasks[index] = store->tasks[index - 1];
        index -= 1;
    }
    store->tasks[position] = *task;
    store->task_count += 1;
    return 1;
}

int erase_task_at(Store *store, int index, Task *removed) {
    if (index < 0 || index >= store->task_count) {
        return 0;
    }
    *removed = store->tasks[index];
    int cursor = index;
    while (cursor + 1 < store->task_count) {
        store->tasks[cursor] = store->tasks[cursor + 1];
        cursor += 1;
    }
    store->task_count -= 1;
    return 1;
}

int restore_task(Store *store, const Task *task) {
    int index = find_task(store, task->id);
    if (index >= 0) {
        store->tasks[index] = *task;
        return 1;
    }
    return insert_task(store, task);
}

void push_action(Store *store, const char *kind, const Task *task) {
    if (store->action_count >= MAX_HISTORY) {
        int cursor = 0;
        while (cursor + 1 < store->action_count) {
            store->actions[cursor] = store->actions[cursor + 1];
            cursor += 1;
        }
        store->action_count -= 1;
    }
    Action *action = &store->actions[store->action_count];
    snprintf(action->kind, sizeof(action->kind), "%s", kind);
    action->snapshot = *task;
    store->action_count += 1;
}

int pop_action(Store *store, Action *action) {
    if (store->action_count == 0) {
        return 0;
    }
    store->action_count -= 1;
    *action = store->actions[store->action_count];
    return 1;
}
