#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

void Registry::reset(i64 budget) {
    state_ = newState(budget);
}

bool Registry::active() const {
    return state_.active;
}

CityState Registry::snapshot() const {
    return state_;
}

void Registry::restore(const CityState &snap) {
    state_ = snap;
}

Building *Registry::get(const string &ident) {
    auto found = state_.buildings.find(ident);
    return found == state_.buildings.end() ? nullptr : &found->second;
}

const Building *Registry::get(const string &ident) const {
    auto found = state_.buildings.find(ident);
    return found == state_.buildings.end() ? nullptr : &found->second;
}

bool Registry::add(const Building &building) {
    if (count() >= 256) return false;
    state_.buildings[building.ident] = building;
    return true;
}

bool Registry::remove(const string &ident) {
    return state_.buildings.erase(ident) > 0;
}

int Registry::count() const {
    return static_cast<int>(state_.buildings.size());
}

vector<Building> Registry::ordered() const {
    vector<Building> lots;
    lots.reserve(state_.buildings.size());
    for (const auto &entry : state_.buildings) lots.push_back(entry.second);
    sort(lots.begin(), lots.end(), [](const Building &left, const Building &right) {
        return left.ident < right.ident;
    });
    return lots;
}

Totals Registry::totals() const {
    Totals totals;
    for (const auto &entry : state_.buildings) {
        const Building &building = entry.second;
        totals.capacity += buildingCapacity(building);
        totals.jobs += buildingJobs(building);
        totals.tax += buildingTax(building);
        totals.upkeep += buildingUpkeep(building);
    }
    return totals;
}

KindCounts Registry::kindCounts() const {
    KindCounts counts;
    for (const auto &entry : state_.buildings) {
        counts.counts[static_cast<int>(entry.second.kind)] += 1;
    }
    return counts;
}

CityState &Registry::raw() {
    return state_;
}

const CityState &Registry::raw() const {
    return state_;
}
