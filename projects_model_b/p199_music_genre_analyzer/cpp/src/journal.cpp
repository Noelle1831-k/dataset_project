#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const string &operation, const string &id) {
    Undo entry;
    entry.operation = operation;
    entry.id = id;
    entries_.push_back(entry);
    ++applied_;
}

void JournalLog::record(const string &operation, const string &id, const Track &prior) {
    Undo entry;
    entry.operation = operation;
    entry.id = id;
    entry.has_prior = true;
    entry.prior = prior;
    entries_.push_back(entry);
    ++applied_;
}

bool JournalLog::pop(Undo &out) {
    if (entries_.empty()) {
        return false;
    }
    out = entries_.back();
    entries_.pop_back();
    return true;
}

size_t JournalLog::depth() const {
    return entries_.size();
}

i64 JournalLog::applied() const {
    return applied_;
}

} // namespace engine
