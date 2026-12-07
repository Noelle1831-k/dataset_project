#include "common.hpp"

namespace engine {

Journal::Journal(i64 limit) : limit_(limit) {}

void Journal::push(const Snapshot &snap) {
    entries_.push_back(snap);
    if (static_cast<i64>(entries_.size()) > limit_) {
        entries_.erase(entries_.begin());
    }
}

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

RollbackResult Journal::rollback(i64 count) {
    RollbackResult result;
    result.actual = std::min(count, depth());
    for (i64 step = 0; step < result.actual; ++step) {
        result.snapshot = entries_.back();
        result.has_snapshot = true;
        entries_.pop_back();
    }
    return result;
}

}  // namespace engine
