#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string& label, const Snapshot& snapshot) {
    if (entries_.size() >= static_cast<size_t>(MAX_JOURNAL)) {
        entries_.erase(entries_.begin());
    }
    JournalEntry entry;
    entry.label = label;
    entry.snapshot = snapshot;
    entries_.push_back(entry);
    total_records_ += 1;
}

bool JournalLog::undo(int steps, string& label, Snapshot& restored) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) {
        return false;
    }
    const size_t index = entries_.size() - static_cast<size_t>(steps);
    label = entries_[index].label;
    restored = entries_[index].snapshot;
    entries_.erase(entries_.begin() + static_cast<ptrdiff_t>(index), entries_.end());
    return true;
}

size_t JournalLog::depth() const {
    return entries_.size();
}

string JournalLog::last_label() const {
    if (entries_.empty()) {
        return "";
    }
    return entries_.back().label;
}
