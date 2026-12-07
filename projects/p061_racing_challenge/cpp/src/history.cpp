#include "app.hpp"

// Bounded snapshot stack backing the UNDO command.

namespace history {

static Snapshot snapshot(const Garage &garage) {
    Snapshot row;
    row.track = garage.track;
    row.laps = garage.laps;
    row.drivers = garage.drivers;
    return row;
}

void push(Garage &garage) {
    garage.snapshots.push_back(snapshot(garage));
    while (garage.snapshots.size() > static_cast<std::size_t>(MAX_SNAPSHOTS)) {
        garage.snapshots.erase(garage.snapshots.begin());
    }
}

std::string undo(Garage &garage) {
    if (garage.snapshots.empty()) {
        return "ERR EMPTY_HISTORY";
    }
    Snapshot row = garage.snapshots.back();
    garage.snapshots.pop_back();
    garage.track = row.track;
    garage.laps = row.laps;
    garage.drivers = row.drivers;
    return "OK UNDO";
}

std::size_t depth(const Garage &garage) {
    return garage.snapshots.size();
}

}
