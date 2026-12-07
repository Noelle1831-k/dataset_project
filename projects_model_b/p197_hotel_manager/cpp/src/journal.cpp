#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::clear() {
    snapshots_.clear();
}

void JournalLog::capture(const HotelState &state) {
    snapshots_.push_back(state);
    if (snapshots_.size() > 64) {
        snapshots_.erase(snapshots_.begin());
    }
}

bool JournalLog::rollback(int steps, HotelState &out) {
    if (steps < 1 || steps > static_cast<int>(snapshots_.size())) {
        return false;
    }
    size_t index = snapshots_.size() - static_cast<size_t>(steps);
    out = snapshots_[index];
    snapshots_.erase(snapshots_.begin() + static_cast<long>(index),
                     snapshots_.end());
    return true;
}

int JournalLog::size() const {
    return static_cast<int>(snapshots_.size());
}
