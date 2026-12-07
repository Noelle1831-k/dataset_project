#include "common.hpp"

using namespace std;
using namespace engine;

const char* const engine::kCategories[5] = {"DEEP", "MEET", "ADMIN", "REVIEW",
                                            "OPS"};

const char* engine::statusCode(Status value) {
    switch (value) {
        case Status::Ok: return "OK";
        case Status::Syntax: return "SYNTAX";
        case Status::BadArg: return "ARG";
        case Status::Range: return "RANGE";
        case Status::NotFound: return "NOTFOUND";
        case Status::Dup: return "DUP";
        case Status::State: return "STATE";
        case Status::Empty: return "EMPTY";
        default: return "UNKNOWN";
    }
}

Task engine::makeTask(const string& tid, const string& cat, i64 est, i64 due) {
    Task task;
    task.tid = tid;
    task.cat = cat;
    task.est = est;
    task.due = due;
    return task;
}

void engine::addTime(Task& task, i64 minutes, i64 focus) {
    task.spent += minutes;
    task.weighted += minutes * focus;
    task.logs += 1;
}

i64 engine::focusAvg(const Task& task) {
    if (task.spent <= 0) {
        return 0;
    }
    return task.weighted / task.spent;
}

i64 engine::timeBps(const Task& task) {
    if (task.est <= 0 || task.spent <= 0) {
        return 0;
    }
    i64 ratio = (task.est * 10000) / task.spent;
    return ratio > kTimeCap ? kTimeCap : ratio;
}

i64 engine::dueBps(const Task& task) {
    if (!task.done) {
        return 0;
    }
    i64 late = task.doneAt - task.due;
    if (late <= 0) {
        return 10000;
    }
    i64 penalty = kLateStep * late;
    return penalty >= 10000 ? 0 : 10000 - penalty;
}

i64 engine::taskScore(const Task& task) {
    if (!task.done) {
        return 0;
    }
    i64 raw = (timeBps(task) * 5 + focusAvg(task) * 3 + dueBps(task) * 2) / 10;
    return raw > kScoreCap ? kScoreCap : raw;
}

string engine::categoryOf(const string& text) {
    string name = text;
    for (size_t index = 0; index < name.size(); ++index) {
        name[index] = static_cast<char>(
            toupper(static_cast<unsigned char>(name[index])));
    }
    for (size_t index = 0; index < 5; ++index) {
        if (name == kCategories[index]) {
            return name;
        }
    }
    return string();
}

string engine::alertFor(const Task& task) {
    i64 score = taskScore(task);
    if (score < kAlertFloor) {
        return "ALERT LOW score=" + to_string(score);
    }
    if (task.spent > task.est * 2) {
        return "ALERT OVERSPEND spent=" + to_string(task.spent);
    }
    return string();
}
