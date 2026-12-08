#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Unit& unit) {
    if (units.count(unit.uid) > 0 || units.size() >= static_cast<size_t>(MAX_UNITS)) {
        return false;
    }
    units[unit.uid] = unit;
    registered += 1;
    return true;
}

Unit* Registry::find(const string& uid) {
    auto entry = units.find(uid);
    return entry == units.end() ? nullptr : &entry->second;
}

const Unit* Registry::find(const string& uid) const {
    auto entry = units.find(uid);
    return entry == units.end() ? nullptr : &entry->second;
}

vector<Unit> Registry::ordered() const {
    vector<Unit> rows;
    for (const auto& entry : units) {
        rows.push_back(entry.second);
    }
    return rows;
}

vector<Unit> Registry::live_units() const {
    vector<Unit> rows;
    for (const auto& entry : units) {
        if (is_live(entry.second)) {
            rows.push_back(entry.second);
        }
    }
    return rows;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.units = units;
    snap.registered = registered;
    snap.destroyed = destroyed;
    return snap;
}

void Registry::restore(const Snapshot& snap) {
    units = snap.units;
    registered = snap.registered;
    destroyed = snap.destroyed;
}

}  // namespace engine
