#include "app.hpp"

namespace query {
bool matches(const Task &task, const std::string &mode) {
    if (mode == "ALL") {
        return true;
    }
    if (mode == "PENDING") {
        return task.status == 0;
    }
    if (mode == "SCHEDULED") {
        return task.status == 1;
    }
    if (mode == "DONE") {
        return task.status == 2;
    }
    if (mode == "URGENT") {
        return task.status != 2 && ranking::pressure(task) <= 100;
    }
    return false;
}

std::vector<Task> filter_tasks(const std::vector<Task> &tasks, const std::string &mode) {
    std::vector<Task> result;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        if (matches(tasks[i], mode)) {
            result.push_back(tasks[i]);
        }
    }
    return result;
}

std::vector<Task> list_tasks(const Store &store, const std::string &mode, int limit) {
    return ranking::top_tasks(filter_tasks(store.tasks, mode), limit);
}

int count_status(const std::vector<Task> &tasks, int status) {
    int count = 0;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        if (tasks[i].status == status) {
            count += 1;
        }
    }
    return count;
}
}
