#include "app.hpp"

Task make_task(int task_id, const string &title, const string &assignee, int priority, int deadline, int effort) {
    Task task;
    task.id = task_id;
    task.title = title;
    task.assignee = assignee;
    task.priority = priority;
    task.deadline = deadline;
    task.effort = effort;
    task.progress = 0;
    return task;
}

Store new_store() {
    Store state;
    state.dropped = 0;
    return state;
}

string status_of(const Task &task) {
    if (task.progress >= 100) {
        return "DONE";
    }
    if (task.progress <= 0) {
        return "OPEN";
    }
    return "ACTIVE";
}

int find_index(const Store &state, int task_id) {
    int count = (int)state.tasks.size();
    for (int index = 0; index < count; index++) {
        if (state.tasks[index].id == task_id) {
            return index;
        }
        if (state.tasks[index].id > task_id) {
            return -1;
        }
    }
    return -1;
}

Task *find_task(Store &state, int task_id) {
    int index = find_index(state, task_id);
    if (index < 0) {
        return NULL;
    }
    return &state.tasks[index];
}

int insert_task(Store &state, const Task &task) {
    size_t index = state.tasks.size();
    while (index > 0 && state.tasks[index - 1].id > task.id) {
        index--;
    }
    state.tasks.insert(state.tasks.begin() + (long)index, task);
    return (int)index;
}

Task remove_at(Store &state, int index) {
    Task task = state.tasks[index];
    state.tasks.erase(state.tasks.begin() + index);
    return task;
}

Task snapshot(const Task &task) {
    return task;
}

void restore(Store &state, const Task &task) {
    insert_task(state, task);
}
