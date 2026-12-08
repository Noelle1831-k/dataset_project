#include "common.hpp"

using namespace std;

namespace engine {

int JournalLog::record(const string& command, const Registry& registry) {
    JournalEntry entry;
    entry.seq = static_cast<int>(entries_.size()) + 1;
    entry.command = command;
    entry.snapshot = registry.snapshot();
    entries_.push_back(entry);
    return entry.seq;
}

int JournalLog::size() const {
    return static_cast<int>(entries_.size());
}

bool JournalLog::rollback(int steps, Registry& registry, int* seq, int* players) {
    if (steps < 1 || steps > static_cast<int>(entries_.size())) {
        return false;
    }
    size_t start = entries_.size() - static_cast<size_t>(steps);
    JournalEntry target = entries_[start];
    registry.restore(target.snapshot);
    entries_.erase(entries_.begin() + static_cast<long>(start), entries_.end());
    *seq = target.seq;
    *players = registry.count();
    return true;
}

}  // namespace engine
