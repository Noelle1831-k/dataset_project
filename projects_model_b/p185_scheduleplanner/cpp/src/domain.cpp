#include "common.hpp"

namespace engine {

constexpr i64 PRIORITY_MIN = 1;
constexpr i64 PRIORITY_MAX = 5;
constexpr i64 EFFORT_MIN = 1;
constexpr i64 EFFORT_MAX = 600;
constexpr i64 DEADLINE_MIN = 1;
constexpr i64 DEADLINE_MAX = 30;

i64 task_score(const Task &task) {
    i64 bonus = std::min<i64>(task.effort, 120);
    return task.priority * 1000 + (31 - task.deadline) * 50 + bonus;
}

static void check_range(i64 value, i64 low, i64 high) {
    if (value < low || value > high) {
        throw ProtocolError(Status::Domain);
    }
}

static void check_name(const std::string &value) {
    if (!valid_name(value)) {
        throw ProtocolError(Status::Type);
    }
}

Task make_task(const std::string &task_id, i64 priority, i64 effort,
               i64 deadline, const std::string &category) {
    check_name(task_id);
    check_name(category);
    check_range(priority, PRIORITY_MIN, PRIORITY_MAX);
    check_range(effort, EFFORT_MIN, EFFORT_MAX);
    check_range(deadline, DEADLINE_MIN, DEADLINE_MAX);
    return Task{task_id, priority, effort, deadline, category};
}

Task task_from_args(const Args &args) {
    return make_task(args.at("id"), decode_int(args, "priority", true).value(),
                     decode_int(args, "effort", true).value(),
                     decode_int(args, "deadline", true).value(),
                     args.at("category"));
}

Task changed_task(const Task &task, const Args &args) {
    i64 priority = task.priority;
    i64 effort = task.effort;
    i64 deadline = task.deadline;
    std::string category = task.category;
    if (args.find("priority") != args.end()) {
        priority = decode_int(args, "priority").value();
    }
    if (args.find("effort") != args.end()) {
        effort = decode_int(args, "effort").value();
    }
    if (args.find("deadline") != args.end()) {
        deadline = decode_int(args, "deadline").value();
    }
    if (args.find("category") != args.end()) {
        category = args.at("category");
    }
    return make_task(task.task_id, priority, effort, deadline, category);
}

} // namespace engine
