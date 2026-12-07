#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::clear() {
    entries_.clear();
}

size_t JournalLog::size() const {
    return entries_.size();
}

void JournalLog::record(const string &label, const Registry::Snapshot &state) {
    if (entries_.size() >= LIMIT) {
        entries_.pop_front();
    }
    entries_.push_back(JournalEntry{label, state});
}

bool JournalLog::undo(Registry &registry, string &label) {
    if (entries_.empty()) {
        return false;
    }
    JournalEntry entry = entries_.back();
    entries_.pop_back();
    registry.restore(entry.state);
    label = entry.label;
    return true;
}
