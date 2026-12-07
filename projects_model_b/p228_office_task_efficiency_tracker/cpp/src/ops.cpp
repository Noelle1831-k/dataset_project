#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const i64 kLogMaxMinutes = 14400;
}

Outcome engine::failure(Status code) {
    Outcome outcome;
    outcome.ok = false;
    outcome.lines.push_back(string("ERR ") + statusCode(code));
    return outcome;
}

OperationEngine::OperationEngine(Registry& registry, JournalLog& journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::guard() const {
    if (registry_.isFull() || journal_.isFull()) {
        throw ParseError(Status::State);
    }
}

Outcome OperationEngine::applyAdd(const Command& cmd) {
    rejectUnknown(cmd, vector<string>{"id", "cat", "est", "due"});
    const string& tid = requireField(cmd, "id");
    if (!isValidId(tid)) {
        throw ParseError(Status::BadArg);
    }
    string cat = categoryOf(requireField(cmd, "cat"));
    if (cat.empty()) {
        throw ParseError(Status::BadArg);
    }
    i64 est = requireInt(cmd, "est", 0, kMaxInt);
    i64 due = requireInt(cmd, "due", 0, kMaxInt);
    guard();
    if (registry_.has(tid)) {
        return failure(Status::Dup);
    }
    Task task = makeTask(tid, cat, est, due);
    registry_.add(task);
    i64 tick = journal_.push("ADD", tid, task);
    Outcome outcome;
    outcome.lines.push_back("OK ADD id=" + tid + " seq=" + to_string(tick));
    return outcome;
}

Outcome OperationEngine::applyLog(const Command& cmd) {
    rejectUnknown(cmd, vector<string>{"id", "min", "focus"});
    const string& tid = requireField(cmd, "id");
    if (!isValidId(tid)) {
        throw ParseError(Status::BadArg);
    }
    i64 minutes = requireInt(cmd, "min", 1, kLogMaxMinutes);
    i64 focus = optionalInt(cmd, "focus", 0, 10000, kFocusDefault);
    guard();
    Task* task = registry_.find(tid);
    if (task == nullptr) {
        return failure(Status::NotFound);
    }
    if (task->done) {
        return failure(Status::State);
    }
    Task snapshot = *task;
    addTime(*task, minutes, focus);
    journal_.push("LOG", tid, snapshot);
    Outcome outcome;
    outcome.lines.push_back("OK LOG id=" + tid + " spent=" + to_string(task->spent)
                            + " focus=" + to_string(focusAvg(*task)));
    return outcome;
}

Outcome OperationEngine::applyDone(const Command& cmd) {
    rejectUnknown(cmd, vector<string>{"id"});
    const string& tid = requireField(cmd, "id");
    if (!isValidId(tid)) {
        throw ParseError(Status::BadArg);
    }
    guard();
    Task* task = registry_.find(tid);
    if (task == nullptr) {
        return failure(Status::NotFound);
    }
    if (task->done) {
        return failure(Status::State);
    }
    Task snapshot = *task;
    i64 tick = journal_.push("DONE", tid, snapshot);
    task->done = true;
    task->doneAt = tick;
    registry_.completed += 1;
    Outcome outcome;
    outcome.lines.push_back("OK DONE id=" + tid + " at=" + to_string(tick)
                            + " score=" + to_string(taskScore(*task)));
    string alert = alertFor(*task);
    if (!alert.empty()) {
        outcome.lines.push_back(alert);
    }
    return outcome;
}

Outcome OperationEngine::applyRemove(const Command& cmd) {
    rejectUnknown(cmd, vector<string>{"id"});
    const string& tid = requireField(cmd, "id");
    if (!isValidId(tid)) {
        throw ParseError(Status::BadArg);
    }
    guard();
    Task* task = registry_.find(tid);
    if (task == nullptr) {
        return failure(Status::NotFound);
    }
    Task snapshot = *task;
    registry_.remove(tid);
    journal_.push("REMOVE", tid, snapshot);
    Outcome outcome;
    outcome.lines.push_back("OK REMOVE id=" + tid);
    return outcome;
}

Outcome OperationEngine::applyRollback(const Command& cmd) {
    rejectUnknown(cmd, vector<string>{"n"});
    i64 steps = requireInt(cmd, "n", 1, kMaxInt);
    if (journal_.size() == 0) {
        return failure(Status::Empty);
    }
    if (static_cast<size_t>(steps) > journal_.size()) {
        return failure(Status::Range);
    }
    i64 applied = journal_.rollback(registry_, steps);
    Outcome outcome;
    outcome.lines.push_back("OK ROLLBACK steps=" + to_string(applied)
                            + " seq=" + to_string(journal_.clock()));
    return outcome;
}
