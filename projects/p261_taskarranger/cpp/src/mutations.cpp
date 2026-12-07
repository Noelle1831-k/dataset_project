#include "app.hpp"

std::string do_add(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ARGS";
    }
    const std::string &task_id = args[0];
    const std::string &title = args[1];
    const std::string &category = args[2];
    if (!valid_id(task_id)) {
        return "ID";
    }
    if (store.find(task_id) != nullptr) {
        return "DUP";
    }
    if (!valid_title(title)) {
        return "TITLE";
    }
    if (!valid_category(category)) {
        return "CAT";
    }
    int priority = 0;
    if (!parse_int(args[3], priority) || !valid_priority(priority)) {
        return "PRIO";
    }
    int duration = 0;
    if (!parse_int(args[4], duration) || !valid_duration(duration)) {
        return "DUR";
    }
    int start = 0;
    if (!parse_int(args[5], start) || !valid_start(start) || !valid_span(start, duration)) {
        return "START";
    }
    if (start >= 0 && store.overlaps(start, duration, "")) {
        return "OVERLAP";
    }
    Task task;
    task.task_id = task_id;
    task.title = title;
    task.category = category;
    task.priority = priority;
    task.duration = duration;
    task.start = start;
    store.add(task);
    return "";
}

std::string do_update(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ARGS";
    }
    const std::string &task_id = args[0];
    if (!valid_id(task_id)) {
        return "ID";
    }
    Task *task = store.find(task_id);
    if (task == nullptr) {
        return "NOID";
    }
    int priority = 0;
    if (!parse_int(args[1], priority) || !valid_priority(priority)) {
        return "PRIO";
    }
    int duration = 0;
    if (!parse_int(args[2], duration) || !valid_duration(duration)) {
        return "DUR";
    }
    int start = 0;
    if (!parse_int(args[3], start) || !valid_start(start) || !valid_span(start, duration)) {
        return "START";
    }
    if (start >= 0 && store.overlaps(start, duration, task_id)) {
        return "OVERLAP";
    }
    task->priority = priority;
    task->duration = duration;
    task->start = start;
    return "";
}

std::string do_delete(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ARGS";
    }
    const std::string &task_id = args[0];
    if (!valid_id(task_id)) {
        return "ID";
    }
    if (store.find(task_id) == nullptr) {
        return "NOID";
    }
    store.remove(task_id);
    return "";
}

std::string do_schedule(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ARGS";
    }
    const std::string &task_id = args[0];
    if (!valid_id(task_id)) {
        return "ID";
    }
    Task *task = store.find(task_id);
    if (task == nullptr) {
        return "NOID";
    }
    int start = 0;
    if (!parse_int(args[1], start) || !valid_start(start) || !valid_span(start, task->duration)) {
        return "START";
    }
    if (start >= 0 && store.overlaps(start, task->duration, task_id)) {
        return "OVERLAP";
    }
    task->start = start;
    return "";
}
