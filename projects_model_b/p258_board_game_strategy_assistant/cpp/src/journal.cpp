#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::clear() {
    entries_.clear();
}

void JournalLog::record(const string& label, const Snapshot& state) {
    JournalEntry entry;
    entry.label = label;
    entry.state = state;
    entries_.push_back(entry);
}

i64 JournalLog::depth() const {
    return static_cast<i64>(entries_.size());
}

bool JournalLog::rewind(i64 steps, Snapshot& restored) {
    if (steps < 1 || steps > depth()) {
        return false;
    }
    size_t index = entries_.size() - static_cast<size_t>(steps);
    restored = entries_[index].state;
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    return true;
}

vector<string> JournalLog::labels() const {
    vector<string> result;
    result.reserve(entries_.size());
    for (const JournalEntry& entry : entries_) {
        result.push_back(entry.label);
    }
    return result;
}

string JournalLog::lastLabel() const {
    if (entries_.empty()) {
        return "";
    }
    return entries_.back().label;
}

void JournalLog::dropOldest(i64 count) {
    if (count <= 0) {
        return;
    }
    size_t amount = static_cast<size_t>(count);
    if (amount >= entries_.size()) {
        entries_.clear();
        return;
    }
    entries_.erase(entries_.begin(), entries_.begin() + static_cast<long>(amount));
}
}
