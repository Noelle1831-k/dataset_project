#include "common.hpp"
using namespace std;
using namespace engine;

Journal::Journal() : snapshots_(1) {}

bool Journal::canRecord() const {
    return static_cast<int>(snapshots_.size()) < MAX_HISTORY;
}

int Journal::version() const {
    return static_cast<int>(snapshots_.size()) - 1;
}

void Journal::record(const Registry &registry) {
    if (!canRecord()) {
        throw ProtocolError("FULL");
    }
    snapshots_.push_back(registry);
}

Registry Journal::restore(i64 target) {
    if (target < 0 || target >= static_cast<i64>(snapshots_.size())) {
        throw ProtocolError("RANGE");
    }
    Registry restored = snapshots_[static_cast<size_t>(target)];
    snapshots_.resize(static_cast<size_t>(target) + 1U);
    return restored;
}
