#include "common.hpp"

using namespace std;
using namespace engine;

int Journal::depth() const {
    return static_cast<int>(snapshots_.size());
}

void Journal::record(const Registry& registry) {
    snapshots_.push_back(registry.snapshot());
    if (depth() > HISTORY_CAP) {
        snapshots_.pop_front();
    }
}

bool Journal::canRollback(int steps) const {
    return steps >= 1 && steps <= depth();
}

bool Journal::rollback(Registry& registry, int steps) {
    if (!canRollback(steps)) {
        return false;
    }
    for (int index = 0; index < steps; ++index) {
        registry.restore(snapshots_.back());
        snapshots_.pop_back();
    }
    return true;
}
