#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::in_range(i64 value, i64 lo, i64 hi) {
    return value >= lo && value <= hi;
}

bool engine::range_ok(const std::string &field, i64 value) {
    if (field == "day") {
        return in_range(value, 0, 6);
    }
    if (field == "start") {
        return in_range(value, 0, 1439);
    }
    if (field == "dur") {
        return in_range(value, 1, 720);
    }
    if (field == "pri") {
        return in_range(value, 1, 5);
    }
    return false;
}

std::string engine::state_name(TaskState state) {
    if (state == TaskState::Done) {
        return "done";
    }
    if (state == TaskState::Skipped) {
        return "skipped";
    }
    return "pending";
}

bool engine::parse_state(const std::string &token, TaskState &out) {
    if (token == "pending") {
        out = TaskState::Pending;
        return true;
    }
    if (token == "done") {
        out = TaskState::Done;
        return true;
    }
    if (token == "skipped") {
        out = TaskState::Skipped;
        return true;
    }
    return false;
}

i64 engine::task_end(const Task &task) {
    return task.start + task.dur;
}

bool engine::overlaps(const Task &a, const Task &b) {
    return a.day == b.day && a.start < task_end(b) && b.start < task_end(a);
}
