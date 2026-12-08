#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(Registry &registry) : registry_(registry) {}

void JournalLog::record(const vector<Task> &snapshot) {
    entries_.push_back(snapshot);
}

int JournalLog::depth() const {
    return static_cast<int>(entries_.size());
}

bool JournalLog::can_rollback(int steps) const {
    return steps >= 1 && steps <= depth();
}

size_t JournalLog::restore_index(int steps) const {
    return entries_.size() - static_cast<size_t>(steps);
}

Reply JournalLog::rollback(int steps) {
    if (!can_rollback(steps)) return error_reply("E_RANGE");
    size_t keep = restore_index(steps);
    registry_.restore(entries_[keep]);
    entries_.erase(entries_.begin() + static_cast<long>(keep), entries_.end());
    return ok_reply("OK ROLLBACK steps=" + to_string(steps) +
                    " remaining=" + to_string(registry_.size()));
}
