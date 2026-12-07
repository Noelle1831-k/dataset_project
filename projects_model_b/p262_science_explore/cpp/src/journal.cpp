#include "common.hpp"

namespace engine {

Journal::Journal(std::size_t limit) : limit_(limit) {}

i64 Journal::record(const std::string& action, const std::string& sid,
                    const std::vector<Session>& snapshot) {
    sequence_ += 1;
    JournalEntry entry;
    entry.seq = sequence_;
    entry.action = action;
    entry.sid = sid;
    entry.snapshot = snapshot;
    entries_.push_back(entry);
    while (entries_.size() > limit_) {
        entries_.pop_front();
    }
    return sequence_;
}

std::size_t Journal::depth() const {
    return entries_.size();
}

std::string Journal::lastAction() const {
    if (entries_.empty()) {
        return "none";
    }
    return entries_.back().action;
}

const JournalEntry* Journal::peek(std::size_t back) const {
    if (back >= entries_.size()) {
        return nullptr;
    }
    return &entries_[entries_.size() - 1 - back];
}

RollbackOutcome Journal::rollback(std::size_t steps) {
    RollbackOutcome outcome;
    while (outcome.applied < steps && !entries_.empty()) {
        outcome.state = entries_.back().snapshot;
        entries_.pop_back();
        outcome.applied += 1;
        outcome.restored = true;
    }
    return outcome;
}

void Journal::clear() {
    entries_.clear();
    sequence_ = 0;
}

}  // namespace engine
