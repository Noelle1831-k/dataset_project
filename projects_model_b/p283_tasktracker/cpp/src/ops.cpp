#include "common.hpp"

using namespace std;
using namespace engine;

bool OperationEngine::conflict(const Task &candidate,
                               const string &ignored) const {
    for (const auto &entry : registry->tasks) {
        if (!ignored.empty() && entry.first == ignored) {
            continue;
        }
        if (overlaps(candidate, entry.second)) {
            return true;
        }
    }
    return false;
}

Status OperationEngine::register_task(const vector<string> &words,
                                      string &out) {
    if (words.size() != 5) {
        return Status::BadArg;
    }
    const string &id = words[0];
    const string &title = words[1];
    i64 priority = 0;
    i64 duration = 0;
    i64 start = 0;
    Status status = parse_uint(words[2], MIN_PRIORITY, MAX_PRIORITY, priority);
    if (status != Status::Ok) {
        return status;
    }
    status = parse_uint(words[3], MIN_DURATION, MAX_DURATION, duration);
    if (status != Status::Ok) {
        return status;
    }
    status = parse_uint(words[4], MIN_START, MAX_MINUTE, start);
    if (status != Status::Ok) {
        return status;
    }
    if (!valid_atom(id, 16) || !valid_atom(title, 24)) {
        return Status::BadArg;
    }
    if (start + duration > MAX_MINUTE) {
        return Status::BadRange;
    }
    const Task task = make_task(id, title, priority, duration, start);
    if (registry->tasks.find(id) != registry->tasks.end()) {
        return Status::Duplicate;
    }
    if (conflict(task, "")) {
        return Status::Conflict;
    }
    journal->push(registry->snapshot());
    registry->add(task);
    out = "OK REGISTERED " + id;
    return Status::Ok;
}

Status OperationEngine::update_task(const string &id,
                                    const vector<string> &pairs,
                                    string &out) {
    if (pairs.empty()) {
        return Status::BadArg;
    }
    const Task *current = registry->get(id);
    if (current == nullptr) {
        return Status::NotFound;
    }
    Task candidate = *current;
    set<string> seen;
    for (const string &token : pairs) {
        string key;
        string raw;
        if (!parse_pair(token, key, raw) || seen.count(key) > 0) {
            return Status::BadArg;
        }
        seen.insert(key);
        i64 value = 0;
        Status status = Status::Ok;
        if (key == "progress") {
            status = parse_uint(raw, MIN_PROGRESS, MAX_PROGRESS, value);
            if (status == Status::Ok) candidate.progress = value;
        } else if (key == "priority") {
            status = parse_uint(raw, MIN_PRIORITY, MAX_PRIORITY, value);
            if (status == Status::Ok) candidate.priority = value;
        } else if (key == "duration") {
            status = parse_uint(raw, MIN_DURATION, MAX_DURATION, value);
            if (status == Status::Ok) candidate.duration = value;
        } else if (key == "start") {
            status = parse_uint(raw, MIN_START, MAX_MINUTE, value);
            if (status == Status::Ok) candidate.start = value;
        } else {
            return Status::BadField;
        }
        if (status != Status::Ok) {
            return status;
        }
    }
    const Status final_status = validate_task(candidate);
    if (final_status != Status::Ok) {
        return final_status;
    }
    if (task_end(candidate) > MAX_MINUTE) {
        return Status::BadRange;
    }
    if (conflict(candidate, id)) {
        return Status::Conflict;
    }
    journal->push(registry->snapshot());
    registry->replace(candidate);
    out = "OK UPDATED " + id;
    return Status::Ok;
}

Status OperationEngine::remove_task(const string &id, string &out) {
    if (!registry->valid_ident(id)) {
        return Status::BadArg;
    }
    if (registry->get(id) == nullptr) {
        return Status::NotFound;
    }
    journal->push(registry->snapshot());
    registry->remove(id);
    out = "OK REMOVED " + id;
    return Status::Ok;
}

Status OperationEngine::rollback(i64 amount, string &out) {
    if (amount < 1 || amount > 1000) {
        return Status::BadRange;
    }
    if (!journal->can_rollback(amount)) {
        return Status::Empty;
    }
    vector<Task> state;
    if (!journal->rollback(amount, state)) {
        return Status::Empty;
    }
    registry->restore(state);
    out = "OK ROLLEDBACK " + to_string(amount);
    return Status::Ok;
}
