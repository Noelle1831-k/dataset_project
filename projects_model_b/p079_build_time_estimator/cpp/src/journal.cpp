#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const string &operation, const string &ident,
                        const Snapshot &state) {
    JournalEntry entry;
    entry.operation = operation;
    entry.ident = ident;
    entry.state = state;
    entries_.push_back(entry);
}

size_t JournalLog::depth() const {
    return entries_.size();
}

string JournalLog::describe_last() const {
    if (entries_.empty()) {
        return "NONE";
    }
    return entries_.back().operation + ":" + entries_.back().ident;
}

bool JournalLog::revert(int steps, Snapshot &target, Status &status) {
    if (steps < 1) {
        status = Status::BadArgument;
        return false;
    }
    if (static_cast<size_t>(steps) > entries_.size()) {
        status = Status::Underflow;
        return false;
    }
    const size_t keep = entries_.size() - static_cast<size_t>(steps);
    target = entries_[keep].state;
    entries_.erase(entries_.begin() + static_cast<long>(keep), entries_.end());
    status = Status::Ok;
    return true;
}

}  // namespace engine
