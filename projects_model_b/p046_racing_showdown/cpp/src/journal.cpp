#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const RaceState &state) {
    if (snapshots_.size() >= limit_) {
        snapshots_.erase(snapshots_.begin());
    }
    snapshots_.push_back(state);
}

Status Journal::undo(int steps, RaceState &out) {
    if (steps < 1 || static_cast<size_t>(steps) > limit_ ||
        snapshots_.size() < static_cast<size_t>(steps)) {
        return Status::NoHistory;
    }
    for (int index = 0; index < steps; ++index) {
        out = snapshots_.back();
        snapshots_.pop_back();
    }
    return Status::Ok;
}

void Journal::clear() {
    snapshots_.clear();
}

size_t Journal::depth() const {
    return snapshots_.size();
}

void Journal::popBack() {
    if (!snapshots_.empty()) {
        snapshots_.pop_back();
    }
}
