#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const Snapshot &snapshot) {
    snapshots_.push_back(snapshot);
}

int Journal::depth() const {
    return static_cast<int>(snapshots_.size());
}

int Journal::restore(int steps, Snapshot &out) {
    int take = std::min(steps, static_cast<int>(snapshots_.size()));
    if (take <= 0) {
        return 0;
    }
    size_t index = snapshots_.size() - static_cast<size_t>(take);
    out = snapshots_[index];
    snapshots_.resize(index);
    return take;
}

void Journal::clear() {
    snapshots_.clear();
}
