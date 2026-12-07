#include "common.hpp"

namespace engine {

void JournalLog::record(const Snapshot &snapshot) {
    entries_.push_back(snapshot);
}

std::size_t JournalLog::depth() const {
    return entries_.size();
}

Snapshot JournalLog::rewind(i64 steps) {
    if (steps < 1 || steps > 100) {
        throw ProtocolError(Status::Domain);
    }
    if (steps > static_cast<i64>(entries_.size())) {
        throw ProtocolError(Status::RollbackDepth);
    }
    std::size_t split = entries_.size() - static_cast<std::size_t>(steps);
    Snapshot target = entries_[split];
    entries_.resize(split);
    return target;
}

} // namespace engine
