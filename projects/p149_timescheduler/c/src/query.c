#include "app.h"

bool is_pending(const Task *task) {
    return task->status == 0;
}

bool is_done(const Task *task) {
    return task->status == 1;
}

bool is_scheduled(const Task *task) {
    return task->status == 0 && task->start >= 0;
}

Task **pending_tasks(State *state, int *count) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (is_pending(&state->tasks[index])) {
            total += 1;
        }
    }
    *count = total;
    if (total == 0) {
        return NULL;
    }
    Task **result = (Task **)malloc(sizeof(Task *) * (size_t)total);
    if (result == NULL) {
        *count = 0;
        return NULL;
    }
    int used = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (is_pending(&state->tasks[index])) {
            result[used] = &state->tasks[index];
            used += 1;
        }
    }
    return result;
}

int count_done(State *state) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (is_done(&state->tasks[index])) {
            total += 1;
        }
    }
    return total;
}

int count_scheduled(const State *state) {
    int total = 0;
    for (int index = 0; index < state->count; index += 1) {
        if (is_scheduled(&state->tasks[index])) {
            total += 1;
        }
    }
    return total;
}

static int schedule_compare(const void *left, const void *right) {
    const Task *first = *(const Task *const *)left;
    const Task *second = *(const Task *const *)right;
    if (first->priority != second->priority) {
        return second->priority - first->priority;
    }
    if (first->deadline != second->deadline) {
        return first->deadline - second->deadline;
    }
    return strcmp(first->id, second->id);
}

Task **schedule_order(State *state, int *count) {
    Task **tasks = pending_tasks(state, count);
    if (*count > 1) {
        qsort(tasks, (size_t)*count, sizeof(Task *), schedule_compare);
    }
    return tasks;
}
