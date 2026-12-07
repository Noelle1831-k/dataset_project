#include "common.hpp"

using namespace std;

namespace engine {

void Journal::record() {
    history_.push_back(registry_.snapshot());
    if (history_.size() > 50) {
        history_.pop_front();
    }
}

bool Journal::can_undo(i64 steps) const {
    return steps >= 1 && steps <= static_cast<i64>(history_.size());
}

int Journal::undo(i64 steps) {
    size_t count = static_cast<size_t>(steps);
    size_t first = history_.size() - count;
    Snapshot target = history_[first];
    history_.erase(history_.begin() + static_cast<long>(first), history_.end());
    registry_.restore(target);
    return static_cast<int>(history_.size());
}

}  // namespace engine
