#include "app.hpp"

static bool matches(const Task &task, const std::string &scope, int minimum) {
    if (task.priority < minimum) {
        return false;
    }
    if (scope == "ALL") {
        return true;
    }
    return task.status() == scope;
}

std::string listTasks(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 2 && parts.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &scope = parts[1];
    if (scope != "ALL" && scope != "PENDING" &&
        scope != "ACTIVE" && scope != "DONE") {
        return "ERR DOMAIN";
    }
    int minimum = 1;
    if (parts.size() == 3) {
        try {
            minimum = parseInteger(parts[2]);
        } catch (...) {
            return "ERR NUM";
        }
        if (minimum < 1 || minimum > 5) {
            return "ERR DOMAIN";
        }
    }
    std::vector<Task *> chosen;
    for (Task *task : store.ordered()) {
        if (matches(*task, scope, minimum)) {
            chosen.push_back(task);
        }
    }
    std::string output = "LIST " + std::to_string(chosen.size());
    for (Task *task : chosen) {
        output += "\nTASK " + task->task_id + " " + task->title + " " +
                  std::to_string(task->priority) + " " +
                  std::to_string(task->duration) + " " +
                  std::to_string(task->deadline) + " " +
                  std::to_string(task->progress) + " " + task->status();
    }
    return output;
}
