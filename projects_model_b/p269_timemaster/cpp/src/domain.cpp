#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const char *PENDING = "pending";
const char *ACTIVE = "active";
const char *DONE = "done";
const i64 NO_DEADLINE = 10001;

bool asciiAlpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

bool validId(const string &value) {
    if (value.empty() || value.size() > 16 || !asciiAlpha(value[0])) {
        return false;
    }
    for (char ch : value) {
        if (!asciiAlpha(ch) && !(ch >= '0' && ch <= '9') && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validName(const string &value) {
    if (value.empty() || value.size() > 24) return false;
    for (unsigned char ch : value) {
        if (ch < 33 || ch > 126) return false;
    }
    return true;
}
}  // namespace

string Task::status() const {
    if (progress >= duration) return DONE;
    if (progress > 0) return ACTIVE;
    return PENDING;
}

i64 Task::score() const {
    i64 worked = std::min(progress, duration);
    i64 ratio = worked * 10000 / duration;
    return priority * 1000 + ratio / 10;
}

i64 Task::effectiveDeadline() const {
    return deadline == 0 ? NO_DEADLINE : deadline;
}

Task Task::copy() const {
    Task result;
    result.tid = tid;
    result.name = name;
    result.duration = duration;
    result.priority = priority;
    result.deadline = deadline;
    result.progress = progress;
    result.seq = seq;
    return result;
}

Task engine::makeTask(const string &tid, const string &name, i64 duration,
                      i64 priority, i64 deadline, i64 seq) {
    if (!validId(tid) || !validName(name)) throw Fault("ARG");
    if (duration < 1 || duration > 600 || priority < 1 || priority > 9 ||
        deadline < 0 || deadline > 10000) {
        throw Fault("ARG");
    }
    Task task;
    task.tid = tid;
    task.name = name;
    task.duration = duration;
    task.priority = priority;
    task.deadline = deadline;
    task.seq = seq;
    return task;
}
