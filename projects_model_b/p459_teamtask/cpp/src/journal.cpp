#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const Snapshot &snapshot) {
    snapshots_.push_back(snapshot);
}

bool Journal::empty() const {
    return snapshots_.empty();
}

size_t Journal::size() const {
    return snapshots_.size();
}

bool Journal::rewind(int count, int &actual, Snapshot &target) {
    if (count <= 0 || snapshots_.empty()) {
        actual = 0;
        return false;
    }
    actual = min(static_cast<size_t>(count), snapshots_.size());
    size_t offset = snapshots_.size() - static_cast<size_t>(actual);
    target = snapshots_[offset];
    snapshots_.erase(snapshots_.begin() + static_cast<long>(offset), snapshots_.end());
    return true;
}
