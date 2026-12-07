#include "app.hpp"

#include <cstddef>

int findTask(const Store &store, int taskId) {
    int low = 0;
    int high = static_cast<int>(store.tasks.size()) - 1;
    while (low <= high) {
        int middle = (low + high) / 2;
        const Task &current = store.tasks[static_cast<std::size_t>(middle)];
        if (current.id == taskId) {
            return middle;
        }
        if (current.id < taskId) {
            low = middle + 1;
        } else {
            high = middle - 1;
        }
    }
    return -1;
}

bool insertTask(Store &store, const Task &task) {
    if (store.tasks.size() >= static_cast<std::size_t>(MAX_TASKS)) {
        return false;
    }
    std::size_t position = 0;
    while (position < store.tasks.size() && store.tasks[position].id < task.id) {
        position += 1;
    }
    store.tasks.insert(store.tasks.begin() + static_cast<long>(position), task);
    return true;
}

bool eraseTaskAt(Store &store, int index, Task &removed) {
    if (index < 0 || index >= static_cast<int>(store.tasks.size())) {
        return false;
    }
    removed = store.tasks[static_cast<std::size_t>(index)];
    store.tasks.erase(store.tasks.begin() + index);
    return true;
}

bool restoreTask(Store &store, const Task &task) {
    int index = findTask(store, task.id);
    if (index >= 0) {
        store.tasks[static_cast<std::size_t>(index)] = task;
        return true;
    }
    return insertTask(store, task);
}

void pushAction(Store &store, const std::string &kind, const Task &task) {
    if (store.actions.size() >= static_cast<std::size_t>(MAX_HISTORY)) {
        store.actions.erase(store.actions.begin());
    }
    Action action;
    action.kind = kind;
    action.snapshot = task;
    store.actions.push_back(action);
}

bool popAction(Store &store, Action &action) {
    if (store.actions.empty()) {
        return false;
    }
    action = store.actions.back();
    store.actions.pop_back();
    return true;
}
