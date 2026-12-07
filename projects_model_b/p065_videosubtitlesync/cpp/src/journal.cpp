#include "common.hpp"
using namespace std;
using namespace engine;

i64 JournalLog::depth() const {
    return static_cast<i64>(snapshots_.size());
}

void JournalLog::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

bool JournalLog::can_rollback(i64 steps) const {
    return steps >= 1 && steps <= depth();
}

i64 JournalLog::rollback(Registry &registry, i64 steps) {
    if (!can_rollback(steps)) return -1;
    for (i64 index = 0; index < steps; ++index) {
        Snapshot saved = snapshots_.back();
        snapshots_.pop_back();
        registry.restore(saved);
    }
    return registry.count();
}

Snapshot JournalLog::latest() const {
    if (snapshots_.empty()) return Snapshot{};
    return snapshots_.back();
}
