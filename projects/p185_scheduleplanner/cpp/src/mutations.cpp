#include "app.hpp"

static std::string check_metrics(const std::vector<std::string> &args, long long *dur, long long *prio, long long *deadline) {
    if (args.size() != 4) {
        return "BAD_ARGS";
    }
    if (!parse_int(args[1], *dur)) {
        return "BAD_ARGS";
    }
    if (!parse_int(args[2], *prio)) {
        return "BAD_ARGS";
    }
    if (!parse_int(args[3], *deadline)) {
        return "BAD_ARGS";
    }
    if (!in_range(*dur, 1, 10000)) {
        return "BAD_ARGS";
    }
    if (!in_range(*prio, 1, 5)) {
        return "BAD_ARGS";
    }
    if (!in_range(*deadline, 0, 1000000)) {
        return "BAD_ARGS";
    }
    return "";
}

std::string do_add(Store &state, const std::vector<std::string> &args) {
    long long dur = 0;
    long long prio = 0;
    long long deadline = 0;
    std::string err = check_metrics(args, &dur, &prio, &deadline);
    if (!err.empty()) {
        return err;
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    if (find_index(state, args[0]) >= 0) {
        return "DUP_ID";
    }
    if (task_count(state) >= MAX_TASKS) {
        return "FULL";
    }
    push_history(state, snapshot(state));
    Task task = make_task(args[0], dur, prio, deadline);
    append_task(state, task);
    return "";
}

std::string do_upd(Store &state, const std::vector<std::string> &args) {
    long long dur = 0;
    long long prio = 0;
    long long deadline = 0;
    std::string err = check_metrics(args, &dur, &prio, &deadline);
    if (!err.empty()) {
        return err;
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    int index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    push_history(state, snapshot(state));
    Task &task = at(state, index);
    task.dur = dur;
    task.prio = prio;
    task.deadline = deadline;
    task.status = STATUS_PENDING;
    task.start = -1;
    task.end = -1;
    task.progress = 0;
    return "";
}

std::string do_del(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "BAD_ARGS";
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    int index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    push_history(state, snapshot(state));
    remove_at(state, index);
    return "";
}

bool overlaps(const Store &state, int skip, long long start, long long end) {
    int index = 0;
    while (index < task_count(state)) {
        if (index != skip) {
            const Task &task = state.tasks[static_cast<std::size_t>(index)];
            if (task.status == STATUS_PLANNED) {
                if (start < task.end && task.start < end) {
                    return true;
                }
            }
        }
        index += 1;
    }
    return false;
}

std::string do_plan(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "BAD_ARGS";
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    long long start = 0;
    if (!parse_int(args[1], start)) {
        return "BAD_ARGS";
    }
    if (!in_range(start, 0, 1000000)) {
        return "BAD_ARGS";
    }
    int index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    Task &task = at(state, index);
    if (task.status == STATUS_DONE) {
        return "STATE";
    }
    long long end = start + task.dur;
    if (overlaps(state, index, start, end)) {
        return "CONFLICT";
    }
    push_history(state, snapshot(state));
    task.status = STATUS_PLANNED;
    task.start = start;
    task.end = end;
    task.progress = 0;
    return "";
}

std::string do_done(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "BAD_ARGS";
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    int index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    Task &task = at(state, index);
    if (task.status != STATUS_PLANNED) {
        return "STATE";
    }
    push_history(state, snapshot(state));
    task.status = STATUS_DONE;
    task.progress = 100;
    return "";
}
