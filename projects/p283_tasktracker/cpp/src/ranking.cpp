#include "app.hpp"

#include <algorithm>

static bool rankLess(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    if (left->progress != right->progress) {
        return left->progress < right->progress;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    if (left->duration != right->duration) {
        return left->duration < right->duration;
    }
    return left->task_id < right->task_id;
}

std::vector<Task *> rankedTasks(Store &store) {
    std::vector<Task *> candidates;
    for (Task *task : store.ordered()) {
        if (task->progress < 100) {
            candidates.push_back(task);
        }
    }
    std::sort(candidates.begin(), candidates.end(), rankLess);
    return candidates;
}

std::string rankCommand(Store &store, const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR ARGS";
    }
    int limit = 0;
    try {
        limit = parseInteger(parts[1]);
    } catch (...) {
        return "ERR NUM";
    }
    if (limit < 1 || limit > 100) {
        return "ERR DOMAIN";
    }
    std::vector<Task *> candidates = rankedTasks(store);
    int shown = std::min(limit, static_cast<int>(candidates.size()));
    std::string output = "RANK " + std::to_string(shown);
    int position = 1;
    for (int index = 0; index < shown; index += 1) {
        Task *task = candidates[index];
        output += "\nRANKED " + std::to_string(position) + " " +
                  task->task_id + " " + std::to_string(task->priority) + " " +
                  std::to_string(task->progress) + " " +
                  std::to_string(task->deadline) + " " + task->status();
        position += 1;
    }
    return output;
}

std::string scheduleCommand(Store &store,
                            const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR ARGS";
    }
    int capacity = 0;
    try {
        capacity = parseInteger(parts[1]);
    } catch (...) {
        return "ERR NUM";
    }
    if (capacity < 1 || capacity > 100000) {
        return "ERR DOMAIN";
    }
    int used = 0;
    int late = 0;
    int count = 0;
    std::string body;
    for (Task *task : rankedTasks(store)) {
        if (used + task->duration > capacity) {
            continue;
        }
        int start = used;
        int end = start + task->duration;
        if (end > task->deadline) {
            late += 1;
        }
        count += 1;
        body += "\nSLOT " + std::to_string(count) + " " + task->task_id +
                " " + std::to_string(start) + " " + std::to_string(end) +
                " " + std::to_string(task->deadline);
        used = end;
    }
    return "SCHEDULE " + std::to_string(count) + " " + std::to_string(used) +
           " " + std::to_string(late) + body;
}
