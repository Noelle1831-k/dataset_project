#include "common.hpp"
using namespace std;
using namespace engine;

Journal::Journal(const Registry &registry) {
    record(registry);
}

void Journal::record(const Registry &registry) {
    snapshots_.push_back(registry.snapshot());
}

int Journal::rollback(int steps, Registry &registry) {
    if (steps < 1) {
        return -1;
    }
    if (static_cast<size_t>(steps) >= snapshots_.size()) {
        return -1;
    }
    size_t target = snapshots_.size() - 1 - static_cast<size_t>(steps);
    registry.restore(snapshots_[target]);
    snapshots_.resize(target + 1);
    return static_cast<int>(registry.count());
}

size_t Journal::depth() const {
    return snapshots_.size();
}
