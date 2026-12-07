#include "common.hpp"

using namespace std;

namespace engine {
void Journal::record(const Snapshot &snapshot, const string &label) {
    JournalEntry entry;
    entry.label = label;
    entry.snapshot = snapshot;
    entries.push_back(entry);
}

size_t Journal::size() const {
    return entries.size();
}

bool Journal::canRewind(i64 steps) const {
    return steps > 0 && static_cast<size_t>(steps) <= entries.size();
}

Snapshot Journal::rewind(i64 steps) {
    const size_t target = entries.size() - static_cast<size_t>(steps);
    Snapshot snapshot = entries[target].snapshot;
    while (entries.size() > target) entries.pop_back();
    return snapshot;
}

string Journal::lastLabel() const {
    return entries.empty() ? "none" : entries.back().label;
}
}  // namespace engine
