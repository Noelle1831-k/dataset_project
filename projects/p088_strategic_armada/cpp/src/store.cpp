#include "app.hpp"

static const ClassSpec SCOUT_SPEC = {100, 12, 20, 1};
static const ClassSpec CRUISER_SPEC = {250, 30, 45, 2};
static const ClassSpec DREAD_SPEC = {600, 70, 90, 4};

const ClassSpec *classSpec(const std::string &cls) {
    if (cls == "SCOUT") {
        return &SCOUT_SPEC;
    }
    if (cls == "CRUISER") {
        return &CRUISER_SPEC;
    }
    if (cls == "DREAD") {
        return &DREAD_SPEC;
    }
    return nullptr;
}

void resetArmada(Armada &state, long long credits, long long fuel) {
    state.ready = true;
    state.credits = credits;
    state.fuel = fuel;
    state.destroyed = 0;
    state.ships.clear();
    state.hist.clear();
}

Ship *findShip(Armada &state, const std::string &sid) {
    std::map<std::string, Ship>::iterator it = state.ships.find(sid);
    if (it == state.ships.end()) {
        return nullptr;
    }
    return &(it->second);
}

void addShip(Armada &state, const Ship &ship) {
    state.ships[ship.sid] = ship;
}

bool removeShip(Armada &state, const std::string &sid) {
    std::map<std::string, Ship>::iterator it = state.ships.find(sid);
    if (it == state.ships.end()) {
        return false;
    }
    state.ships.erase(it);
    return true;
}

std::vector<std::string> orderedIds(const Armada &state) {
    std::vector<std::string> ids;
    ids.reserve(state.ships.size());
    for (std::map<std::string, Ship>::const_iterator it = state.ships.begin();
         it != state.ships.end(); ++it) {
        ids.push_back(it->first);
    }
    return ids;
}

Snapshot takeSnapshot(const Armada &state) {
    Snapshot snap;
    snap.credits = state.credits;
    snap.fuel = state.fuel;
    snap.destroyed = state.destroyed;
    for (std::map<std::string, Ship>::const_iterator it = state.ships.begin();
         it != state.ships.end(); ++it) {
        snap.ships.push_back(it->second);
    }
    return snap;
}

void restoreSnapshot(Armada &state, const Snapshot &snap) {
    state.credits = snap.credits;
    state.fuel = snap.fuel;
    state.destroyed = snap.destroyed;
    state.ready = true;
    state.ships.clear();
    for (std::size_t i = 0; i < snap.ships.size(); i += 1) {
        const Ship &ship = snap.ships[i];
        state.ships[ship.sid] = ship;
    }
}

std::string formatShipLine(const Ship &ship) {
    std::string line = "SHIP " + ship.sid + " " + ship.cls;
    line += " power=" + std::to_string(ship.power);
    line += " hull=" + std::to_string(ship.hull);
    return line;
}
