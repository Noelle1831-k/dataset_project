#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    snapshots_.clear();
}

void Journal::record(const Snapshot &snapshot) {
    snapshots_.push_back(snapshot);
    if (snapshots_.size() > LIMIT) snapshots_.erase(snapshots_.begin());
}

size_t Journal::count() const {
    return snapshots_.size();
}

bool Journal::rewind(size_t steps, Snapshot &out) {
    if (steps < 1 || steps > snapshots_.size()) return false;
    size_t index = snapshots_.size() - steps;
    out = snapshots_[index];
    snapshots_.resize(index);
    return true;
}
