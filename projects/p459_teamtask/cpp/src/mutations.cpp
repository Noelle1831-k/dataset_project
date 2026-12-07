#include "app.hpp"

std::string cmd_member(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    const std::string mid = args[0];
    const std::string name = args[1];
    int capacity = 0;
    if (!valid_id(mid) || !valid_id(name)) {
        return "ERR ARG";
    }
    if (!parse_int(args[2], capacity)) {
        return "ERR ARG";
    }
    if (!in_range(capacity, 0, 100000)) {
        return "ERR RANGE";
    }
    if (find_member(store, mid) != NULL) {
        return "ERR EXISTS";
    }
    Member member;
    member.id = mid;
    member.name = name;
    member.capacity = capacity;
    store.members[mid] = member;
    record_add(store, "MEMBER_ADD", mid);
    return "OK MEMBER " + mid;
}

std::string cmd_task(Store &store, const std::vector<std::string> &args) {
    if (args.size() < 6) {
        return "ERR ARG";
    }
    const std::string tid = args[0];
    const std::string assignee = args[1];
    int priority = 0;
    int deadline = 0;
    int estimate = 0;
    std::string title = join_title(args, 5);
    if (!valid_id(tid) || !valid_id(assignee)) {
        return "ERR ARG";
    }
    if (title.size() > 120) {
        return "ERR ARG";
    }
    if (!parse_int(args[2], priority) || !parse_int(args[3], deadline) || !parse_int(args[4], estimate)) {
        return "ERR ARG";
    }
    if (!in_range(priority, 1, 5)) {
        return "ERR RANGE";
    }
    if (!in_range(deadline, 0, 100000)) {
        return "ERR RANGE";
    }
    if (!in_range(estimate, 1, 100000)) {
        return "ERR RANGE";
    }
    if (find_task(store, tid) != NULL) {
        return "ERR EXISTS";
    }
    if (find_member(store, assignee) == NULL) {
        return "ERR NOTFOUND";
    }
    Task task;
    task.id = tid;
    task.title = title;
    task.assignee = assignee;
    task.priority = priority;
    task.deadline = deadline;
    task.estimate = estimate;
    task.logged = 0;
    task.status = "TODO";
    store.tasks[tid] = task;
    record_add(store, "TASK_ADD", tid);
    return "OK TASK " + tid;
}

std::string cmd_assign(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    Task *task = find_task(store, args[0]);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    if (find_member(store, args[1]) == NULL) {
        return "ERR NOTFOUND";
    }
    if (task->assignee == args[1]) {
        return "ERR STATE";
    }
    record_prev(store, "ASSIGN", args[0], *task);
    task->assignee = args[1];
    return "OK ASSIGN " + args[0];
}

std::string cmd_log(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    Task *task = find_task(store, args[0]);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    int minutes = 0;
    if (!parse_int(args[1], minutes)) {
        return "ERR ARG";
    }
    if (!in_range(minutes, 1, 100000)) {
        return "ERR RANGE";
    }
    if (task->status == "DONE") {
        return "ERR STATE";
    }
    if (task->logged + minutes > 1000000) {
        return "ERR RANGE";
    }
    record_prev(store, "LOG", args[0], *task);
    task->logged += minutes;
    return "OK LOG " + args[0];
}

std::string cmd_status(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    std::string status = parse_status(args[1]);
    Task *task = find_task(store, args[0]);
    if (status.empty()) {
        return "ERR ARG";
    }
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    if (task->status == status) {
        return "ERR STATE";
    }
    record_prev(store, "STATUS", args[0], *task);
    task->status = status;
    return "OK STATUS " + args[0];
}

std::string cmd_del(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    Task *task = find_task(store, args[0]);
    if (task == NULL) {
        return "ERR NOTFOUND";
    }
    record_prev(store, "TASK_DEL", args[0], *task);
    store.tasks.erase(args[0]);
    return "OK DEL " + args[0];
}
