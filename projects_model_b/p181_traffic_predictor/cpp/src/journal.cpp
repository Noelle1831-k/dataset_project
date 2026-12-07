#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const Snapshot& snapshot) {
    frames_.push_back(snapshot);
}

i64 JournalLog::depth() const {
    return static_cast<i64>(frames_.size());
}

i64 JournalLog::rollback(i64 steps, Snapshot& target) {
    if (steps <= 0 || frames_.empty()) {
        return 0;
    }
    i64 count = std::min<i64>(steps, static_cast<i64>(frames_.size()));
    size_t width = static_cast<size_t>(count);
    target = frames_[frames_.size() - width];
    frames_.erase(frames_.end() - static_cast<std::ptrdiff_t>(width),
                  frames_.end());
    return count;
}

void JournalLog::clear() {
    frames_.clear();
}
