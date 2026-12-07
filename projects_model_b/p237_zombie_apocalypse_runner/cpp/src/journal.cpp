#include "common.hpp"

namespace engine {

void Journal::record(const std::string &label, const Snapshot &snapshot) {
    JournalEntry entry;
    entry.label = label;
    entry.snapshot = snapshot;
    entries_.push_back(entry);
    while (entries_.size() > LIMIT) {
        entries_.pop_front();
    }
}

size_t Journal::depth() const {
    return entries_.size();
}

bool Journal::can_rollback(i64 steps) const {
    return steps >= 1 && static_cast<size_t>(steps) <= entries_.size();
}

bool Journal::rollback(i64 steps, Snapshot &state) {
    if (!can_rollback(steps)) {
        return false;
    }
    for (i64 step = 0; step < steps; ++step) {
        state = entries_.back().snapshot;
        entries_.pop_back();
    }
    return true;
}

}  // namespace engine
