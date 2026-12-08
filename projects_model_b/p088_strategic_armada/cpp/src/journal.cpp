#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const SavedState &state, const string &label) {
    Entry entry;
    entry.label = label;
    entry.state = state;
    entries_.push_back(entry);
}

i64 Journal::size() const {
    return static_cast<i64>(entries_.size());
}

i64 Journal::rewind(i64 steps, const function<void(const SavedState &)> &apply) {
    i64 available = static_cast<i64>(entries_.size());
    i64 actual = steps < available ? steps : available;
    if (actual == 0) return 0;
    size_t first = entries_.size() - static_cast<size_t>(actual);
    SavedState chosen = entries_[first].state;
    entries_.erase(entries_.begin() + static_cast<long>(first), entries_.end());
    apply(chosen);
    return actual;
}
