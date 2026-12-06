#include "app.hpp"

std::string addTask(Store &db, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ARGS";
    }
    const std::string &taskId = args[0];
    const std::string &name = args[1];
    if (!isId(taskId) || !isName(name)) {
        return "ARG";
    }
    int priority = 0;
    int duration = 0;
    int slot = 0;
    if (!parseRanged(args[2], 1, 5, priority)) {
        return "RANGE";
    }
    if (!parseRanged(args[3], 1, 480, duration)) {
        return "RANGE";
    }
    if (!parseRanged(args[4], 0, 1439, slot)) {
        return "RANGE";
    }
    if (hasTask(db, taskId)) {
        return "DUPLICATE";
    }
    Task task = makeTask(taskId, name, priority, duration, slot);
    if (!insertTask(db, task)) {
        return "FULL";
    }
    Record entry;
    entry.kind = "ADD";
    entry.id = taskId;
    entry.hasPrev = false;
    record(db, entry);
    return "";
}

std::string updateTask(Store &db, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ARGS";
    }
    const std::string &taskId = args[0];
    if (!isId(taskId)) {
        return "ARG";
    }
    int priority = 0;
    int duration = 0;
    int slot = 0;
    if (!parseRanged(args[1], 1, 5, priority)) {
        return "RANGE";
    }
    if (!parseRanged(args[2], 1, 480, duration)) {
        return "RANGE";
    }
    if (!parseRanged(args[3], 0, 1439, slot)) {
        return "RANGE";
    }
    Task *task = getTask(db, taskId);
    if (task == NULL) {
        return "NOENT";
    }
    Record entry;
    entry.kind = "UPDATE";
    entry.id = taskId;
    entry.hasPrev = true;
    entry.prev = *task;
    task->priority = priority;
    task->duration = duration;
    task->slot = slot;
    record(db, entry);
    return "";
}

std::string deleteTask(Store &db, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ARGS";
    }
    const std::string &taskId = args[0];
    if (!isId(taskId)) {
        return "ARG";
    }
    Task *task = getTask(db, taskId);
    if (task == NULL) {
        return "NOENT";
    }
    Record entry;
    entry.kind = "DEL";
    entry.id = taskId;
    entry.hasPrev = true;
    entry.prev = *task;
    removeTask(db, taskId);
    record(db, entry);
    return "";
}
