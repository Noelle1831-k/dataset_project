#include "app.hpp"

Task makeTask(const std::string &id, const std::string &name, int priority,
              int duration, int deadline) {
    Task task;
    task.id = id;
    task.name = name;
    task.priority = priority;
    task.duration = duration;
    task.deadline = deadline;
    task.status = 0;
    task.start = -1;
    task.end = -1;
    return task;
}

State createState() {
    State state;
    state.lastStart = 0;
    state.lastEnd = 0;
    state.lastUsed = 0;
    state.hasPlan = false;
    return state;
}

int findIndex(const State &state, const std::string &id) {
    int index = 0;
    while (index < static_cast<int>(state.tasks.size())) {
        if (state.tasks[static_cast<size_t>(index)].id == id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Task *findTask(State &state, const std::string &id) {
    int index = findIndex(state, id);
    if (index < 0) {
        return nullptr;
    }
    return &state.tasks[static_cast<size_t>(index)];
}

bool insertTask(State &state, const Task &task) {
    if (state.tasks.size() >= static_cast<size_t>(CAPACITY)) {
        return false;
    }
    state.tasks.push_back(task);
    return true;
}

bool removeTask(State &state, const std::string &id) {
    int index = findIndex(state, id);
    if (index < 0) {
        return false;
    }
    state.tasks.erase(state.tasks.begin() + index);
    return true;
}

void clearSchedule(State &state) {
    for (size_t index = 0; index < state.tasks.size(); index += 1) {
        state.tasks[index].start = -1;
        state.tasks[index].end = -1;
    }
}

std::vector<Task> cloneTasks(const std::vector<Task> &tasks) {
    std::vector<Task> copy = tasks;
    return copy;
}

void restoreState(State &state, const HistoryEntry &entry) {
    state.tasks = entry.tasks;
    state.lastStart = entry.lastStart;
    state.lastEnd = entry.lastEnd;
    state.lastUsed = entry.lastUsed;
    state.hasPlan = entry.hasPlan;
}
