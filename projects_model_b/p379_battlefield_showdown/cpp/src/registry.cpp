#include "common.hpp"

namespace engine {

Registry::Registry() {
    for (const string &name : {"ALPHA", "BRAVO", "CHARLIE"}) {
        zones[name] = zone_initial();
    }
}

bool Registry::add(const Unit &unit) {
    if (units.count(unit.callsign) != 0) {
        return false;
    }
    units[unit.callsign] = unit;
    return true;
}

Unit *Registry::find(const string &callsign) {
    auto found = units.find(callsign);
    return found == units.end() ? nullptr : &found->second;
}

const Unit *Registry::find(const string &callsign) const {
    auto found = units.find(callsign);
    return found == units.end() ? nullptr : &found->second;
}

vector<Unit> Registry::all_units() const {
    vector<Unit> roster;
    for (const auto &entry : units) {
        roster.push_back(entry.second);
    }
    std::sort(roster.begin(), roster.end(),
              [](const Unit &left, const Unit &right) {
                  return left.callsign < right.callsign;
              });
    return roster;
}

vector<Unit> Registry::team_units(Team team) const {
    vector<Unit> roster;
    for (const Unit &unit : all_units()) {
        if (unit.team == team) {
            roster.push_back(unit);
        }
    }
    return roster;
}

size_t Registry::size() const {
    return units.size();
}

i64 Registry::active_count() const {
    i64 total = 0;
    for (const auto &entry : units) {
        if (entry.second.status == UnitStatus::Active) {
            total += 1;
        }
    }
    return total;
}

Snapshot Registry::export_state() const {
    Snapshot snapshot;
    snapshot.tick = tick;
    snapshot.units = all_units();
    snapshot.zones = zones;
    return snapshot;
}

void Registry::restore(const Snapshot &snapshot) {
    tick = snapshot.tick;
    units.clear();
    for (const Unit &unit : snapshot.units) {
        units[unit.callsign] = unit;
    }
    zones = snapshot.zones;
}

Zone &Registry::zone(const string &name) {
    return zones.at(name);
}

const Zone &Registry::zone(const string &name) const {
    return zones.at(name);
}

void Registry::bump_tick() {
    tick += 1;
}

}  // namespace engine
