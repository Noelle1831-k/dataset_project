#include "app.h"

void init_store(Store *state) {
    memset(state, 0, sizeof(Store));
}

void make_task(Task *task, int task_id, const char *title, const char *assignee, int priority, int deadline, int effort) {
    memset(task, 0, sizeof(Task));
    task->id = task_id;
    snprintf(task->title, sizeof task->title, "%s", title);
    snprintf(task->assignee, sizeof task->assignee, "%s", assignee);
    task->priority = priority;
    task->deadline = deadline;
    task->effort = effort;
    task->progress = 0;
}

const char *status_of(const Task *task) {
    if (task->progress >= 100) {
        return "DONE";
    }
    if (task->progress <= 0) {
        return "OPEN";
    }
    return "ACTIVE";
}

int find_index(const Store *state, int task_id) {
    for (int index = 0; index < state->count; index++) {
        if (state->tasks[index].id == task_id) {
            return index;
        }
        if (state->tasks[index].id > task_id) {
            return -1;
        }
    }
    return -1;
}

Task *find_task(Store *state, int task_id) {
    int index = find_index(state, task_id);
    if (index < 0) {
        return NULL;
    }
    return &state->tasks[index];
}

int insert_task(Store *state, const Task *task) {
    int index = state->count;
    while (index > 0 && state->tasks[index - 1].id > task->id) {
        state->tasks[index] = state->tasks[index - 1];
        index--;
    }
    state->tasks[index] = *task;
    state->count++;
    return index;
}

Task remove_at(Store *state, int index) {
    Task task = state->tasks[index];
    for (int move = index; move + 1 < state->count; move++) {
        state->tasks[move] = state->tasks[move + 1];
    }
    state->count--;
    return task;
}
