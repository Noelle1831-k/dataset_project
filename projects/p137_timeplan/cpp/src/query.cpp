#include "app.hpp"

#include <cstddef>

bool taskMatches(const Task &task, const std::string &mode, int low, int high) {
    if (task.deadline < low || task.deadline > high) {
        return false;
    }
    if (mode == "open") {
        return !task.done;
    }
    if (mode == "done") {
        return task.done;
    }
    return true;
}

std::vector<Task> selectTasks(const Store &store, const std::string &mode, int low, int high) {
    std::vector<Task> selected;
    std::size_t index = 0;
    while (index < store.tasks.size()) {
        const Task &task = store.tasks[index];
        if (taskMatches(task, mode, low, high)) {
            selected.push_back(task);
        }
        index += 1;
    }
    return selected;
}

std::string formatTask(const Task &task) {
    std::string status = task.done ? "DONE" : "OPEN";
    return std::to_string(task.id) + " " + std::to_string(task.deadline) + " " +
        std::to_string(task.duration) + " " + std::to_string(task.priority) + " " +
        std::to_string(task.progress) + " " + status;
}

std::vector<std::string> listRows(const Store &store, const std::string &mode, int low, int high) {
    std::vector<Task> selected = selectTasks(store, mode, low, high);
    std::vector<std::string> rows;
    for (std::size_t index = 0; index < selected.size(); index += 1) {
        rows.push_back(formatTask(selected[index]));
    }
    rows.push_back("END " + std::to_string(selected.size()));
    return rows;
}
