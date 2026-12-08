#include "common.hpp"

using namespace std;
using namespace engine;

size_t JournalLog::depth() const {
    return frames_.size();
}

void JournalLog::capture(const Registry& registry) {
    frames_.push_back(registry.snapshot());
}

i64 JournalLog::rollback(Registry& registry, i64 steps) {
    i64 available = static_cast<i64>(frames_.size());
    i64 effective = steps < available ? steps : available;
    if (effective <= 0) {
        return 0;
    }
    size_t targetIndex = static_cast<size_t>(available - effective);
    registry.restore(frames_[targetIndex]);
    frames_.erase(frames_.begin() + static_cast<long>(targetIndex), frames_.end());
    return effective;
}

void JournalLog::clear() {
    frames_.clear();
}
