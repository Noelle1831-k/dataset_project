#include "app.hpp"

namespace store {

static const std::size_t MAX_HISTORY = 8192;

Store makeStore() {
    Store state;
    return state;
}

int findEmp(const Store &state, int empId) {
    std::size_t index = 0;
    while (index < state.emps.size()) {
        if (state.emps[index].id == empId) {
            return static_cast<int>(index);
        }
        index += 1;
    }
    return -1;
}

int findTask(const Store &state, int taskId) {
    for (std::size_t index = 0; index < state.tasks.size(); index++) {
        if (state.tasks[index].id == taskId) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

ll empLoad(const Store &state, int empId) {
    ll total = 0;
    for (std::size_t index = 0; index < state.tasks.size(); index++) {
        const Task &task = state.tasks[index];
        if (task.status == "active" && task.emp == empId) {
            total += task.effort;
        }
    }
    return total;
}

int activeTaskCount(const Store &state, int empId) {
    int count = 0;
    for (std::size_t index = 0; index < state.tasks.size(); index++) {
        const Task &task = state.tasks[index];
        if (task.status == "active" && task.emp == empId) {
            count += 1;
        }
    }
    return count;
}

void insertEmp(Store &state, const Employee &emp) {
    std::size_t position = 0;
    while (position < state.emps.size() && state.emps[position].id < emp.id) {
        position += 1;
    }
    state.emps.insert(state.emps.begin() + static_cast<std::ptrdiff_t>(position), emp);
}

void insertTask(Store &state, const Task &task) {
    std::size_t position = 0;
    while (position < state.tasks.size() && state.tasks[position].id < task.id) {
        position += 1;
    }
    state.tasks.insert(state.tasks.begin() + static_cast<std::ptrdiff_t>(position), task);
}

bool removeEmp(Store &state, int empId) {
    int index = findEmp(state, empId);
    if (index < 0) {
        return false;
    }
    state.emps.erase(state.emps.begin() + index);
    return true;
}

bool removeTask(Store &state, int taskId) {
    int index = findTask(state, taskId);
    if (index < 0) {
        return false;
    }
    state.tasks.erase(state.tasks.begin() + index);
    return true;
}

void pushHistory(Store &state, const UndoRecord &record) {
    if (state.history.size() >= MAX_HISTORY) {
        state.history.erase(state.history.begin());
    }
    state.history.push_back(record);
}

Task cloneTask(const Task &task) {
    Task copy;
    copy.id = task.id;
    copy.project = task.project;
    copy.skill = task.skill;
    copy.effort = task.effort;
    copy.priority = task.priority;
    copy.status = task.status;
    copy.emp = task.emp;
    return copy;
}

}
