#include "common.hpp"
using namespace std;
using namespace engine;

void JournalLog::record(const Snapshot &snapshot) {
    checkpoints_.push_back(snapshot);
}

size_t JournalLog::size() const {
    return checkpoints_.size();
}

Snapshot JournalLog::restore_last() {
    if (checkpoints_.empty()) {
        throw CommandError("HISTORY");
    }
    Snapshot snapshot = std::move(checkpoints_.back());
    checkpoints_.pop_back();
    return snapshot;
}

void JournalLog::peek_steps(int steps) const {
    if (steps < 0) {
        throw CommandError("RANGE");
    }
    if (steps > static_cast<int>(checkpoints_.size())) {
        throw CommandError("HISTORY");
    }
}

void JournalLog::discard_all() {
    checkpoints_.clear();
}
