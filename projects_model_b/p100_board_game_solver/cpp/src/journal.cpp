#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::reset(const Snapshot& snapshot) {
    snapshots_.clear();
    snapshots_.push_back(snapshot);
    cursor_ = 0;
}

void Journal::record(const Snapshot& snapshot) {
    if (cursor_ + 1 < snapshots_.size()) {
        snapshots_.resize(cursor_ + 1);
    }
    snapshots_.push_back(snapshot);
    cursor_ = snapshots_.size() - 1;
}

size_t Journal::available() const {
    return cursor_;
}

string Journal::undo(size_t steps, Snapshot& out) {
    if (snapshots_.empty()) {
        return "EMPTY";
    }
    if (steps < 1 || steps > cursor_) {
        return "RANGE";
    }
    cursor_ -= steps;
    out = snapshots_[cursor_];
    return "";
}
