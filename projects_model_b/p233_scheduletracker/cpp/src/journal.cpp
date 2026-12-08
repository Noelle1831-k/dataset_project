#include "common.hpp"

using namespace std;
using namespace engine;

i64 Journal::depth() const { return static_cast<i64>(snapshots_.size()); }

void Journal::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

i64 Journal::rollback(Registry &registry, i64 steps) {
    i64 applied = 0;
    i64 remaining = steps;
    while (remaining > 0 && !snapshots_.empty()) {
        Snapshot state = snapshots_.back();
        snapshots_.pop_back();
        registry.restore(state);
        applied += 1;
        remaining -= 1;
    }
    return applied;
}

void Journal::clear() {
    snapshots_.clear();
}
