#include "common.hpp"

using namespace std;

namespace engine {

Journal::Journal(size_t limit) : limit_(limit) {}

size_t Journal::depth() const {
    return snapshots_.size();
}

void Journal::capture(const State &state) {
    snapshots_.push_back(state);
    if (snapshots_.size() > limit_) {
        snapshots_.erase(snapshots_.begin());
    }
}

bool Journal::can_restore(i64 steps) const {
    return steps > 0 && static_cast<size_t>(steps) <= snapshots_.size();
}

State Journal::restore(i64 steps) {
    State restored;
    for (i64 step = 0; step < steps; ++step) {
        restored = snapshots_.back();
        snapshots_.pop_back();
    }
    return restored;
}

} // namespace engine
