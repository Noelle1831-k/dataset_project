#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string& verb, const Registry& registry) {
    entries.push_back(JournalEntry{verb, registry.clone()});
    total_records += 1;
    while (static_cast<int>(entries.size()) > SNAPSHOT_DEPTH) {
        entries.erase(entries.begin());
    }
}

int Journal::depth() const {
    return static_cast<int>(entries.size());
}

bool Journal::rollback(int steps, Registry& restored) {
    if (steps < 1 || steps > static_cast<int>(entries.size())) {
        return false;
    }
    const int keep = static_cast<int>(entries.size()) - steps;
    restored = entries[static_cast<size_t>(keep)].state;
    entries.erase(entries.begin() + keep, entries.end());
    total_rollbacks += 1;
    return true;
}
