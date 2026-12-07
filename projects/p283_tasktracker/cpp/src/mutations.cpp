#include "app.hpp"

std::string addTask(Store &store, History &history,
                    const std::vector<std::string> &parts) {
    if (parts.size() != 6) {
        return "ERR ARGS";
    }
    const std::string &task_id = parts[1];
    const std::string &title = parts[2];
    if (!validId(task_id) || !validTitle(title)) {
        return "ERR NUM";
    }
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    try {
        priority = parseInteger(parts[3]);
        duration = parseInteger(parts[4]);
        deadline = parseInteger(parts[5]);
    } catch (...) {
        return "ERR NUM";
    }
    if (priority < 1 || priority > 5) {
        return "ERR DOMAIN";
    }
    if (duration < 1 || duration > 480) {
        return "ERR DOMAIN";
    }
    if (deadline < 0 || deadline > 1000000) {
        return "ERR DOMAIN";
    }
    if (store.exists(task_id)) {
        return "ERR EXISTS";
    }
    store.insert(Task(task_id, title, priority, duration, deadline, 0));
    history.record("ADD", nullptr, task_id);
    return "OK ADD " + task_id;
}

std::string updateTask(Store &store, History &history,
                       const std::vector<std::string> &parts) {
    if (parts.size() != 5) {
        return "ERR ARGS";
    }
    const std::string &task_id = parts[1];
    if (!validId(task_id)) {
        return "ERR NUM";
    }
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    try {
        priority = parseInteger(parts[2]);
        duration = parseInteger(parts[3]);
        deadline = parseInteger(parts[4]);
    } catch (...) {
        return "ERR NUM";
    }
    if (priority < 1 || priority > 5) {
        return "ERR DOMAIN";
    }
    if (duration < 1 || duration > 480) {
        return "ERR DOMAIN";
    }
    if (deadline < 0 || deadline > 1000000) {
        return "ERR DOMAIN";
    }
    Task *task = store.get(task_id);
    if (task == nullptr) {
        return "ERR NOT_FOUND";
    }
    Task before = task->clone();
    task->priority = priority;
    task->duration = duration;
    task->deadline = deadline;
    history.record("UPDATE", &before, task_id);
    return "OK UPDATE " + task_id;
}

std::string deleteTask(Store &store, History &history,
                       const std::vector<std::string> &parts) {
    if (parts.size() != 2) {
        return "ERR ARGS";
    }
    const std::string &task_id = parts[1];
    if (!validId(task_id)) {
        return "ERR NUM";
    }
    Task *task = store.get(task_id);
    if (task == nullptr) {
        return "ERR NOT_FOUND";
    }
    Task before = task->clone();
    store.remove(task_id);
    history.record("DEL", &before, task_id);
    return "OK DEL " + task_id;
}

std::string setProgress(Store &store, History &history,
                        const std::vector<std::string> &parts) {
    if (parts.size() != 3) {
        return "ERR ARGS";
    }
    const std::string &task_id = parts[1];
    if (!validId(task_id)) {
        return "ERR NUM";
    }
    int percent = 0;
    try {
        percent = parseInteger(parts[2]);
    } catch (...) {
        return "ERR NUM";
    }
    if (percent < 0 || percent > 100) {
        return "ERR DOMAIN";
    }
    Task *task = store.get(task_id);
    if (task == nullptr) {
        return "ERR NOT_FOUND";
    }
    Task before = task->clone();
    task->progress = percent;
    history.record("PROGRESS", &before, task_id);
    return "OK PROGRESS " + task_id + " " + std::to_string(percent) +
           " " + task->status();
}
