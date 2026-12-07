#include "common.hpp"
using namespace std;
using namespace engine;

static const size_t MAX_DEPTH = 256;

Journal::Journal(Registry &registry) : registry_(registry) {}

void Journal::capture(const string &label) {
    if (snapshots_.size() >= MAX_DEPTH) {
        snapshots_.erase(snapshots_.begin());
        labels_.erase(labels_.begin());
    }
    snapshots_.push_back(registry_.snapshot());
    labels_.push_back(label);
}

size_t Journal::depth() const {
    return snapshots_.size();
}

bool Journal::rollback(size_t steps, size_t &remaining) {
    if (steps < 1 || steps > snapshots_.size()) {
        remaining = snapshots_.size();
        return false;
    }
    size_t target = snapshots_.size() - steps;
    RegistryState state = snapshots_[target];
    snapshots_.erase(snapshots_.begin() + static_cast<ptrdiff_t>(target), snapshots_.end());
    labels_.erase(labels_.begin() + static_cast<ptrdiff_t>(target), labels_.end());
    registry_.restore(state);
    remaining = snapshots_.size();
    return true;
}

vector<string> Journal::recent_labels(size_t limit) const {
    size_t start = labels_.size() > limit ? labels_.size() - limit : 0;
    return vector<string>(labels_.begin() + static_cast<ptrdiff_t>(start), labels_.end());
}
