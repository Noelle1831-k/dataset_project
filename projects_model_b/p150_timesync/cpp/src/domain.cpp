#include "common.hpp"

using namespace std;
using namespace engine;

int Task::endMinute() const {
    return start + duration;
}

bool engine::validSlot(int duration, int start) {
    return duration >= MIN_DURATION && duration <= MAX_DURATION &&
           start >= 0 && start < DAY_MINUTES && start + duration <= DAY_MINUTES;
}

bool engine::makeTask(const string &id, const string &title, int priority,
                      int duration, int start, Task &out) {
    if (priority < MIN_PRIORITY || priority > MAX_PRIORITY ||
        !validSlot(duration, start)) {
        return false;
    }
    out.id = id;
    out.title = title;
    out.priority = priority;
    out.duration = duration;
    out.start = start;
    out.status = TaskStatus::Open;
    out.progress = 0;
    return true;
}

i64 engine::scoreOf(const Task &task) {
    i64 base = static_cast<i64>(task.progress) *
               static_cast<i64>(6 - task.priority);
    return base + (task.status == TaskStatus::Done ? 50 : 0);
}

string engine::statusName(TaskStatus status) {
    return status == TaskStatus::Done ? "DONE" : "OPEN";
}

bool engine::parseStatus(const string &text, TaskStatus &status) {
    string upper = Lexer::upper(text);
    if (upper == "OPEN") {
        status = TaskStatus::Open;
        return true;
    }
    if (upper == "DONE") {
        status = TaskStatus::Done;
        return true;
    }
    return false;
}
