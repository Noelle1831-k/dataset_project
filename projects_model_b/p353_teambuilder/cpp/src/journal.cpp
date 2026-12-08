#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(size_t limit) : limit_(limit) {}

void JournalLog::record(const Registry& registry) {
    snapshots_.push_back(registry.snapshot());
    if (snapshots_.size() > limit_) {
        snapshots_.pop_front();
    }
}

size_t JournalLog::size() const {
    return snapshots_.size();
}

size_t JournalLog::rollback(Registry& registry, size_t steps) {
    if (snapshots_.empty()) {
        throw EngineError(Status::Empty);
    }
    size_t restored = 0;
    while (restored < steps && !snapshots_.empty()) {
        registry.restore(snapshots_.back());
        snapshots_.pop_back();
        ++restored;
    }
    return restored;
}
