#include "../src/common.hpp"
using namespace std;
namespace engine {

bool Repository::add(const Unit& unit) {
    if (units.find(unit.ident) != units.end()) return false;
    units.emplace(unit.ident, unit);
    return true;
}

Unit *Repository::find(const string& ident) {
    auto entry = units.find(ident);
    return entry == units.end() ? nullptr : &entry->second;
}

vector<const Unit *> Repository::ordered() const {
    vector<string> keys;
    keys.reserve(units.size());
    for (const auto& entry : units) keys.push_back(entry.first);
    sort(keys.begin(), keys.end());
    vector<const Unit *> rows;
    rows.reserve(keys.size());
    for (const string& key : keys) rows.push_back(&units.at(key));
    return rows;
}

map<string, i64> Repository::counts() const {
    map<string, i64> result{{"ACTIVE", 0}, {"DAMAGED", 0}, {"DOWN", 0}};
    for (const auto& entry : units) result[entry.second.status] += 1;
    return result;
}

Snapshot Repository::snapshot() const {
    return Snapshot{units, operations, sorties, rollbacks};
}

void Repository::restore(const Snapshot& state) {
    units = state.units;
    operations = state.operations;
    sorties = state.sorties;
    rollbacks = state.rollbacks;
}
}
