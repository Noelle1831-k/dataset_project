#include "common.hpp"

using namespace std;
using namespace engine;

size_t Journal::count() const {
    return entries_.size();
}

bool Journal::has_capacity() const {
    return static_cast<int>(entries_.size()) < kMaxJournal;
}

bool Journal::record(const string &operation, const string &id, const Condition *before) {
    if (!has_capacity()) {
        return false;
    }
    JournalEntry entry;
    entry.operation = operation;
    entry.id = id;
    entry.before_valid = before != nullptr;
    if (before != nullptr) {
        entry.before = clone_condition(*before);
    }
    entries_.push_back(entry);
    return true;
}

Status Journal::rewind(Registry &registry, int steps) {
    if (steps <= 0) {
        return Status::BadArg;
    }
    if (steps > static_cast<int>(entries_.size())) {
        return Status::Empty;
    }
    for (int index = 0; index < steps; ++index) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (!entry.before_valid) {
            registry.remove(entry.id);
        } else {
            registry.replace(clone_condition(entry.before));
        }
    }
    return Status::Ok;
}
