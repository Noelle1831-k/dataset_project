// Bounded snapshot history with exact rollback replay.

#include "common.hpp"

namespace engine {

void JournalLog::push(const Photo& photo) {
    Snapshot snapshot;
    snapshot.colors = photo.colors;
    snapshot.masks = photo.masks;
    snapshot.version = photo.version;
    states_.push_back(snapshot);
    if (states_.size() > static_cast<std::size_t>(JOURNAL_CAP)) {
        states_.erase(states_.begin());
    }
}

std::size_t JournalLog::depth() const {
    return states_.size();
}

bool JournalLog::rollback(Photo& photo, int steps) {
    if (steps < 1) {
        return false;
    }
    if (static_cast<std::size_t>(steps) >= states_.size()) {
        return false;
    }
    const std::size_t offset = states_.size() - static_cast<std::size_t>(steps);
    const Snapshot& target = states_[offset - 1];
    photo.colors = target.colors;
    photo.masks = target.masks;
    photo.version = target.version;
    states_.erase(states_.begin() + static_cast<std::ptrdiff_t>(offset), states_.end());
    return true;
}

}  // namespace engine
