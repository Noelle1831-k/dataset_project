#include "app.hpp"

Store::Store() : tick(0), budget(0) {
    units.clear();
}

void Store::reset(long long start_budget) {
    tick = 0;
    budget = start_budget;
    units.clear();
}

void Store::add(const Unit &unit) {
    units[unit.uid] = unit;
}

Unit *Store::get(const std::string &uid) {
    std::map<std::string, Unit>::iterator it = units.find(uid);
    if (it == units.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::has(const std::string &uid) const {
    return units.find(uid) != units.end();
}

bool Store::remove(const std::string &uid) {
    std::map<std::string, Unit>::iterator it = units.find(uid);
    if (it == units.end()) {
        return false;
    }
    units.erase(it);
    return true;
}

std::vector<std::string> Store::ids() const {
    std::vector<std::string> out;
    for (std::map<std::string, Unit>::const_iterator it = units.begin(); it != units.end(); ++it) {
        out.push_back(it->first);
    }
    return out;
}

std::vector<std::string> Store::liveIds() const {
    std::vector<std::string> out;
    for (std::map<std::string, Unit>::const_iterator it = units.begin(); it != units.end(); ++it) {
        if (it->second.status != "RETIRED") {
            out.push_back(it->first);
        }
    }
    return out;
}

long long Store::countStatus(const std::string &status) const {
    long long total = 0;
    for (std::map<std::string, Unit>::const_iterator it = units.begin(); it != units.end(); ++it) {
        if (it->second.status == status) {
            total += 1;
        }
    }
    return total;
}

Snapshot capture(const Store &store) {
    Snapshot snap;
    snap.tick = store.tick;
    snap.budget = store.budget;
    snap.units = store.units;
    return snap;
}

void restore(Store &store, const Snapshot &snap) {
    store.tick = snap.tick;
    store.budget = snap.budget;
    store.units = snap.units;
}
