#include "app.hpp"

#include <algorithm>

static const std::size_t CAPACITY = 1024;

std::string statusOf(const Task &task) {
    if (task.progress >= 100) {
        return "done";
    }
    return "open";
}

Task *findTask(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.tasks.size(); i += 1) {
        if (store.tasks[i].id == id) {
            return &store.tasks[i];
        }
    }
    return NULL;
}

const Task *findTask(const Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.tasks.size(); i += 1) {
        if (store.tasks[i].id == id) {
            return &store.tasks[i];
        }
    }
    return NULL;
}

bool insertTask(Store &store, const Task &task) {
    if (store.tasks.size() >= CAPACITY) {
        return false;
    }
    if (findTask(store, task.id) != NULL) {
        return false;
    }
    store.tasks.push_back(task);
    return true;
}

bool removeTask(Store &store, const std::string &id) {
    for (std::size_t i = 0; i < store.tasks.size(); i += 1) {
        if (store.tasks[i].id == id) {
            store.tasks.erase(store.tasks.begin() + static_cast<std::ptrdiff_t>(i));
            return true;
        }
    }
    return false;
}

bool replaceTask(Store &store, const std::string &id, const Task &task) {
    for (std::size_t i = 0; i < store.tasks.size(); i += 1) {
        if (store.tasks[i].id == id) {
            store.tasks[i] = task;
            return true;
        }
    }
    return false;
}

static bool taskIdLess(const Task &left, const Task &right) {
    return left.id < right.id;
}

std::vector<Task> sortedTasks(const Store &store) {
    std::vector<Task> copy = store.tasks;
    std::sort(copy.begin(), copy.end(), taskIdLess);
    return copy;
}
