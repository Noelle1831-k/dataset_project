#include "common.hpp"
using namespace std;
using namespace engine;

size_t Journal::depth() const {
    return snapshots_.size();
}

void Journal::capture(const Registry &registry) {
    snapshots_.push_back(registry);
}

string Journal::canUndo(i64 steps) const {
    if (snapshots_.empty()) {
        return "EMPTY";
    }
    if (steps < 1 || steps > static_cast<i64>(snapshots_.size())) {
        return "RANGE";
    }
    return "";
}

bool Journal::undo(Registry &registry, i64 steps) {
    if (canUndo(steps) != "") {
        return false;
    }
    size_t count = static_cast<size_t>(steps);
    registry.restore(snapshots_[snapshots_.size() - count]);
    snapshots_.erase(snapshots_.end() - count, snapshots_.end());
    return true;
}

void Journal::clear() {
    snapshots_.clear();
}

size_t Journal::lastSize() const {
    if (snapshots_.empty()) {
        return 0;
    }
    return snapshots_.back().athleteCount() + snapshots_.back().recordCount();
}
