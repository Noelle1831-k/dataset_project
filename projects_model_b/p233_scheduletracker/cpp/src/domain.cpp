#include "common.hpp"

using namespace std;
using namespace engine;

Task domain::make_task(i64 id, const string &name, i64 start, i64 duration,
                       i64 priority) {
    Task task;
    task.task_id = id;
    task.name = name;
    task.start = start;
    task.duration = duration;
    task.priority = priority;
    return task;
}

Task domain::build_update(const Task &previous, i64 start, i64 duration,
                          i64 priority) {
    Task task = previous;
    task.start = start;
    task.duration = duration;
    task.priority = priority;
    return task;
}

string domain::priority_label(i64 priority) {
    if (priority >= 5) {
        return "CRITICAL";
    }
    if (priority >= 4) {
        return "HIGH";
    }
    if (priority >= 3) {
        return "NORMAL";
    }
    if (priority >= 2) {
        return "LOW";
    }
    return "MINIMAL";
}
