#include "common.hpp"

using namespace std;
using namespace engine;

Journal::Journal(size_t limit) : limit_(limit) {}

void Journal::record(const string &label, const Registry &registry) {
    if (entries_.size() >= limit_) {
        entries_.pop_front();
    }
    entries_.push_back(JournalEntry{label, registry.snapshot()});
}

i64 Journal::undo(i64 steps, Registry &registry) {
    if (steps < 1 || steps > static_cast<i64>(entries_.size())) {
        throw ProtocolError("NO_HISTORY");
    }
    size_t keep = entries_.size() - static_cast<size_t>(steps);
    registry.restore(entries_[keep].state);
    entries_.resize(keep);
    return steps;
}

size_t Journal::depth() const {
    return entries_.size();
}

string Journal::latestLabel() const {
    return entries_.empty() ? "NONE" : entries_.back().label;
}
