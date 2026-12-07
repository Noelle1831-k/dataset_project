#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::clear() {
    entries.clear();
}

void Journal::record(const Snapshot &snap, const string &action) {
    entries.push_back(JournalEntry{action, snap});
    while (entries.size() > 64) entries.pop_front();
}

int Journal::count() const {
    return static_cast<int>(entries.size());
}

bool Journal::take(int steps, Snapshot &out) {
    if (steps < 1 || steps > static_cast<int>(entries.size())) return false;
    size_t target = entries.size() - static_cast<size_t>(steps);
    out = entries[target].state;
    entries.erase(entries.begin() + static_cast<long>(target), entries.end());
    return true;
}
