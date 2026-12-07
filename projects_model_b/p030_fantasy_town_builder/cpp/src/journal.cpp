#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    records.clear();
}

void Journal::capture(const string& operation, const TownState& current,
                      const vector<Building>& buildings) {
    records.push_back({operation, current, buildings});
    if (records.size() > 64) {
        records.pop_front();
    }
}

size_t Journal::depth() const {
    return records.size();
}

optional<Snapshot> Journal::undo(i64 steps) {
    if (steps <= 0 || static_cast<size_t>(steps) > records.size()) {
        return nullopt;
    }
    const size_t index = records.size() - static_cast<size_t>(steps);
    Snapshot snapshot = records[index];
    records.erase(records.begin() + static_cast<ptrdiff_t>(index), records.end());
    return snapshot;
}
