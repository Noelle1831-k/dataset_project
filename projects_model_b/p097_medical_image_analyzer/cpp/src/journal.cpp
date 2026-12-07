#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t cap) : limit_(cap == 0 ? 1 : cap) {}

void Journal::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
    if (snapshots_.size() > limit_) {
        snapshots_.erase(snapshots_.begin());
    }
}

size_t Journal::depth() const {
    return snapshots_.size();
}

bool Journal::rollback(Registry &registry, i64 steps, i64 &actual,
                       i64 &remaining) {
    if (snapshots_.empty()) {
        actual = 0;
        remaining = 0;
        return false;
    }
    i64 available = static_cast<i64>(snapshots_.size());
    actual = min<i64>(steps, available);
    size_t index = snapshots_.size() - static_cast<size_t>(actual);
    vector<Study> restored = snapshots_[index];
    snapshots_.erase(snapshots_.begin() + static_cast<long>(index),
                     snapshots_.end());
    registry.restore(restored);
    remaining = static_cast<i64>(snapshots_.size());
    return true;
}
