#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const Registry &registry) {
    history_.push_back(registry.snapshot());
}

size_t JournalLog::size() const {
    return history_.size();
}

size_t JournalLog::rollback(Registry &registry, int steps) {
    if (steps < 1 || steps > 100) {
        fail("RANGE", "steps=" + to_string(steps));
    }
    if (static_cast<size_t>(steps) > history_.size()) {
        fail("NOT_ENOUGH", "history=" + to_string(history_.size()) +
                                " requested=" + to_string(steps));
    }
    size_t count = static_cast<size_t>(steps);
    registry.restore(history_[history_.size() - count]);
    history_.erase(history_.end() - static_cast<long>(count), history_.end());
    return count;
}
}  // namespace engine
