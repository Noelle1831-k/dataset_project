#include "app.hpp"

std::string addTask(Store &store, int taskId, int deadline, int duration, int priority) {
    if (findTask(store, taskId) >= 0) {
        return "DUPLICATE";
    }
    Task task = {taskId, deadline, duration, priority, 0, false};
    if (!insertTask(store, task)) {
        return "CAPACITY";
    }
    recordAction(store, "ADD", task);
    return "";
}

std::string updateTask(Store &store, int taskId, int deadline, int duration, int priority) {
    int index = findTask(store, taskId);
    if (index < 0) {
        return "NOT_FOUND";
    }
    Task &task = store.tasks[static_cast<std::size_t>(index)];
    recordAction(store, "UPD", task);
    task.deadline = deadline;
    task.duration = duration;
    task.priority = priority;
    return "";
}

std::string deleteTask(Store &store, int taskId) {
    int index = findTask(store, taskId);
    if (index < 0) {
        return "NOT_FOUND";
    }
    Task task = store.tasks[static_cast<std::size_t>(index)];
    recordAction(store, "DEL", task);
    Task removed;
    eraseTaskAt(store, index, removed);
    return "";
}

std::string completeTask(Store &store, int taskId) {
    int index = findTask(store, taskId);
    if (index < 0) {
        return "NOT_FOUND";
    }
    Task &task = store.tasks[static_cast<std::size_t>(index)];
    if (task.done) {
        return "ALREADY_DONE";
    }
    recordAction(store, "COMP", task);
    task.done = true;
    task.progress = 100;
    return "";
}
