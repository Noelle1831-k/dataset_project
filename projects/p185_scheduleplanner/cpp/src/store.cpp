#include "app.hpp"

Task make_task(const std::string &id, long long dur, long long prio, long long deadline) {
    Task task;
    task.id = id;
    task.dur = dur;
    task.prio = prio;
    task.deadline = deadline;
    task.status = STATUS_PENDING;
    task.start = -1;
    task.end = -1;
    task.progress = 0;
    return task;
}

Store new_store() {
    Store state;
    state.tasks.clear();
    state.hist.clear();
    return state;
}

int find_index(const Store &state, const std::string &id) {
    int index = 0;
    while (index < static_cast<int>(state.tasks.size())) {
        if (state.tasks[static_cast<std::size_t>(index)].id == id) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int task_count(const Store &state) {
    return static_cast<int>(state.tasks.size());
}

Task &at(Store &state, int index) {
    return state.tasks[static_cast<std::size_t>(index)];
}

int append_task(Store &state, const Task &task) {
    if (static_cast<int>(state.tasks.size()) >= MAX_TASKS) {
        return -1;
    }
    state.tasks.push_back(task);
    return static_cast<int>(state.tasks.size()) - 1;
}

bool remove_at(Store &state, int index) {
    int pos = index;
    while (pos + 1 < static_cast<int>(state.tasks.size())) {
        state.tasks[static_cast<std::size_t>(pos)] = state.tasks[static_cast<std::size_t>(pos + 1)];
        pos += 1;
    }
    if (state.tasks.empty()) {
        return false;
    }
    state.tasks.pop_back();
    return true;
}

Snapshot snapshot(const Store &state) {
    Snapshot snap;
    snap.tasks = state.tasks;
    return snap;
}

void restore(Store &state, const Snapshot &snap) {
    state.tasks = snap.tasks;
}
