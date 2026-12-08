#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::clear() {
    entries_.clear();
}

void JournalLog::record(const string &kind, const GameState &state,
                        const map<string, Squad> &squads) {
    JournalEntry entry;
    entry.kind = kind;
    entry.state = state;
    entry.squads = squads;
    entries_.push_back(entry);
}

size_t JournalLog::depth() const {
    return entries_.size();
}

bool JournalLog::replay(int steps, JournalEntry &out) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size()) return false;
    size_t index = entries_.size() - static_cast<size_t>(steps);
    out = entries_[index];
    entries_.erase(entries_.begin() + static_cast<long>(index), entries_.end());
    return true;
}
