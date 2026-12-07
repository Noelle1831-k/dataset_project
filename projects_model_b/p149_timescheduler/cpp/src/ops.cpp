#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::checkpoint() {
    journal_.remember(registry_);
}

void OperationEngine::register_task(const Task &task) {
    if (registry_.find(task.id) != nullptr) {
        throw CommandError{ErrorCode::Duplicate};
    }
    checkpoint();
    registry_.add(task);
}

void OperationEngine::update(const string &task_id, const string &field, const string &value) {
    Task *task = registry_.find(task_id);
    if (task == nullptr) {
        throw CommandError{ErrorCode::NotFound};
    }
    Task replacement = *task;
    if (field == "title") {
        replacement.title = value;
    } else if (field == "status") {
        replacement.status = value;
    } else {
        throw CommandError{ErrorCode::Field};
    }
    checkpoint();
    registry_.put(replacement);
}

void OperationEngine::update_number(const string &task_id, const string &field, i64 value) {
    Task *task = registry_.find(task_id);
    if (task == nullptr) {
        throw CommandError{ErrorCode::NotFound};
    }
    Task replacement = *task;
    if (field == "priority") {
        replacement.priority = value;
    } else if (field == "duration") {
        replacement.duration = value;
        if (dom_scheduled(replacement) && registry_.has_conflict(replacement)) {
            throw CommandError{ErrorCode::Conflict};
        }
    } else {
        throw CommandError{ErrorCode::Field};
    }
    checkpoint();
    registry_.put(replacement);
}

void OperationEngine::schedule(const string &task_id, i64 start) {
    Task *task = registry_.find(task_id);
    if (task == nullptr) {
        throw CommandError{ErrorCode::NotFound};
    }
    if (task->status == "DONE" || dom_scheduled(*task)) {
        throw CommandError{ErrorCode::State};
    }
    Task candidate = *task;
    candidate.start = start;
    if (candidate.start + candidate.duration > DAY_MINUTES) {
        throw CommandError{ErrorCode::Range};
    }
    if (registry_.has_conflict(candidate)) {
        throw CommandError{ErrorCode::Conflict};
    }
    checkpoint();
    registry_.put(candidate);
}

void OperationEngine::remove(const string &task_id) {
    if (registry_.find(task_id) == nullptr) {
        throw CommandError{ErrorCode::NotFound};
    }
    checkpoint();
    registry_.erase(task_id);
}

void OperationEngine::rollback(i64 count) {
    if (count < 1 || count > 100) {
        throw CommandError{ErrorCode::Range};
    }
    if (static_cast<size_t>(count) > journal_.available()) {
        throw CommandError{ErrorCode::NoHistory};
    }
    journal_.rollback(registry_, count);
}
