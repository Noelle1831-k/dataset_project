#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const int MAX_SNAPSHOTS = 50;
}

void JournalLog::clear() {
    entries_.clear();
}

void JournalLog::record(const CityState &snapshot, const string &label) {
    Entry entry;
    entry.label = label;
    entry.state = snapshot;
    entries_.push_back(entry);
    if (static_cast<int>(entries_.size()) > MAX_SNAPSHOTS) {
        entries_.erase(entries_.begin());
    }
}

int JournalLog::count() const {
    return static_cast<int>(entries_.size());
}

bool JournalLog::canRollback(int amount) const {
    return amount >= 1 && amount <= count();
}

CityState JournalLog::popLast() {
    if (entries_.empty()) return CityState{};
    CityState state = entries_.back().state;
    entries_.pop_back();
    return state;
}

vector<string> JournalLog::labels() const {
    vector<string> names;
    for (const Entry &entry : entries_) names.push_back(entry.label);
    return names;
}
