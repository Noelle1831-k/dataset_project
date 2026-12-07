#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const map<i64, Athlete>& snapshot) {
    entries.push_back(snapshot);
    if (entries.size() > capacity) {
        entries.erase(entries.begin());
    }
}

bool Journal::rollback(Registry& registry, i64 steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries.size()) {
        return false;
    }
    size_t offset = static_cast<size_t>(steps);
    auto target = entries[entries.size() - offset];
    entries.erase(entries.end() - offset, entries.end());
    registry.restore(target);
    return true;
}

size_t Journal::size() const {
    return entries.size();
}
