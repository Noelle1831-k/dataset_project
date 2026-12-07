#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::addRepresentative(const Representative& rep) {
    if (representatives.count(rep.rep_id) > 0 || representatives.size() >= kMaxReps) {
        return false;
    }
    representatives.emplace(rep.rep_id, rep);
    return true;
}

const Representative* Registry::findRepresentative(const string& rep_id) const {
    auto found = representatives.find(rep_id);
    return found == representatives.end() ? nullptr : &found->second;
}

bool Registry::putTerritory(const Territory& territory) {
    if (territories.count(territory.territory_id) == 0 &&
        territories.size() >= kMaxTerritories) {
        return false;
    }
    territories[territory.territory_id] = territory;
    return true;
}

const Territory* Registry::findTerritory(const string& territory_id) const {
    auto found = territories.find(territory_id);
    return found == territories.end() ? nullptr : &found->second;
}

void Registry::discardTerritory(const string& territory_id) {
    territories.erase(territory_id);
}

vector<Territory> Registry::allTerritories() const {
    vector<string> keys;
    keys.reserve(territories.size());
    for (const auto& pair : territories) {
        keys.push_back(pair.first);
    }
    sort(keys.begin(), keys.end());
    vector<Territory> rows;
    rows.reserve(keys.size());
    for (const string& key : keys) {
        rows.push_back(territories.at(key));
    }
    return rows;
}
