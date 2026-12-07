#include "common.hpp"

using namespace std;
using namespace engine;

Task engine::dom_make_task(const string &id, const string &title, i64 priority, i64 duration) {
    Task task;
    task.id = id;
    task.title = title;
    task.priority = priority;
    task.duration = duration;
    task.status = "PENDING";
    task.start = -1;
    return task;
}

bool engine::dom_scheduled(const Task &task) {
    return task.start >= 0;
}

i64 engine::dom_end(const Task &task) {
    return dom_scheduled(task) ? task.start + task.duration : -1;
}

bool engine::dom_overlap(i64 first_start, i64 first_end, i64 second_start, i64 second_end) {
    return first_start < second_end && second_start < first_end;
}

bool engine::dom_conflict(const Task &first, const Task &second) {
    if (!dom_scheduled(first) || !dom_scheduled(second)) {
        return false;
    }
    return dom_overlap(first.start, dom_end(first), second.start, dom_end(second));
}

bool engine::dom_valid_status(const string &status) {
    return status == "PENDING" || status == "ACTIVE" || status == "DONE";
}

string engine::dom_render(const Task &task) {
    string start = dom_scheduled(task) ? to_string(task.start) : "none";
    return "id=" + task.id + " title=" + task.title + " priority=" + to_string(task.priority) +
           " duration=" + to_string(task.duration) + " status=" + task.status + " start=" + start;
}

const char *engine::dom_error_name(ErrorCode code) {
    switch (code) {
        case ErrorCode::Syntax:
            return "SYNTAX";
        case ErrorCode::Range:
            return "RANGE";
        case ErrorCode::Field:
            return "FIELD";
        case ErrorCode::Duplicate:
            return "DUPLICATE";
        case ErrorCode::NotFound:
            return "NOT_FOUND";
        case ErrorCode::Conflict:
            return "CONFLICT";
        case ErrorCode::State:
            return "STATE";
        case ErrorCode::NoHistory:
            return "NO_HISTORY";
        case ErrorCode::UnknownCommand:
            return "UNKNOWN_CMD";
        default:
            return "INTERNAL";
    }
}
