#include "common.hpp"

namespace engine {

using namespace std;

void Registry::reset(int zoneCount) {
    zones = zoneCount;
    tick = 0;
    nextSeq = 1;
    units.clear();
}

bool Registry::initialized() const {
    return zones > 0;
}

size_t Registry::size() const {
    return units.size();
}

void Registry::append(const Unit &unit) {
    units.push_back(unit);
    nextSeq = unit.seq + 1;
}

Unit *Registry::find(const string &uid) {
    for (Unit &unit : units) {
        if (unit.uid == uid && unit.active) {
            return &unit;
        }
    }
    return nullptr;
}

Unit &Registry::requireUnit(const string &uid) {
    Unit *unit = find(uid);
    if (unit == nullptr) {
        throw EngineError("NOT_FOUND");
    }
    return *unit;
}

vector<Unit> Registry::activeUnits() const {
    vector<Unit> found;
    for (const Unit &unit : units) {
        if (unit.active) {
            found.push_back(unit);
        }
    }
    return found;
}

int Registry::activeCount() const {
    int total = 0;
    for (const Unit &unit : units) {
        if (unit.active) {
            total++;
        }
    }
    return total;
}

i64 Registry::totalStr(const string *side) const {
    i64 total = 0;
    for (const Unit &unit : units) {
        if (unit.active && (side == nullptr || unit.side == *side)) {
            total += unit.strength;
        }
    }
    return total;
}

i64 Registry::totalMorale(const string *side) const {
    i64 total = 0;
    for (const Unit &unit : units) {
        if (unit.active && (side == nullptr || unit.side == *side)) {
            total += unit.morale;
        }
    }
    return total;
}

int Registry::zoneCount(int zone) const {
    int total = 0;
    for (const Unit &unit : units) {
        if (unit.active && unit.zone == zone) {
            total++;
        }
    }
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.zones = zones;
    snap.tick = tick;
    snap.nextSeq = nextSeq;
    snap.units = units;
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    zones = snap.zones;
    tick = snap.tick;
    nextSeq = snap.nextSeq;
    units = snap.units;
}

}  // namespace engine
