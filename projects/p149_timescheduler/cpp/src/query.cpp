#include "app.hpp"

#include <algorithm>

bool isPending(const Task &task) {
    return task.status == 0;
}

bool isDone(const Task &task) {
    return task.status == 1;
}

bool isScheduled(const Task &task) {
    return task.status == 0 && task.start >= 0;
}

std::vector<Task *> pendingTasks(State &state) {
    std::vector<Task *> result;
    for (size_t index = 0; index < state.tasks.size(); index += 1) {
        if (isPending(state.tasks[index])) {
            result.push_back(&state.tasks[index]);
        }
    }
    return result;
}

std::vector<Task *> doneTasks(State &state) {
    std::vector<Task *> result;
    for (size_t index = 0; index < state.tasks.size(); index += 1) {
        if (isDone(state.tasks[index])) {
            result.push_back(&state.tasks[index]);
        }
    }
    return result;
}

static bool scheduleBefore(const Task *first, const Task *second) {
    if (first->priority != second->priority) {
        return first->priority > second->priority;
    }
    if (first->deadline != second->deadline) {
        return first->deadline < second->deadline;
    }
    return first->id < second->id;
}

std::vector<Task *> scheduleOrder(State &state) {
    std::vector<Task *> tasks = pendingTasks(state);
    std::sort(tasks.begin(), tasks.end(), scheduleBefore);
    return tasks;
}

int countScheduled(const State &state) {
    int total = 0;
    for (size_t index = 0; index < state.tasks.size(); index += 1) {
        if (isScheduled(state.tasks[index])) {
            total += 1;
        }
    }
    return total;
}
