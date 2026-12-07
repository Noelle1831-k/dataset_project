#include "common.hpp"

namespace engine {

JournalLog::JournalLog(i64 limit) : limit_(limit) {}

void JournalLog::record(const Snapshot& snapshot) {
    if (limit_ > 0) {
        if (static_cast<i64>(frames_.size()) >= limit_) {
            frames_.erase(frames_.begin());
        }
        frames_.push_back(snapshot);
    }
    totalRecords_ += 1;
}

i64 JournalLog::depth() const {
    return static_cast<i64>(frames_.size());
}

i64 JournalLog::totalRecords() const {
    return totalRecords_;
}

Status JournalLog::rollback(i64 count, Registry& registry) {
    if (frames_.empty()) {
        return Status::Empty;
    }
    const i64 available = static_cast<i64>(frames_.size());
    if (count <= 0 || count > available) {
        return Status::Range;
    }
    const std::size_t keep = static_cast<std::size_t>(available - count);
    const Snapshot snapshot = frames_[keep];
    registry.restore(snapshot);
    frames_.resize(keep);
    registry.counters().rollbacks += 1;
    return Status::Ok;
}

}  // namespace engine
