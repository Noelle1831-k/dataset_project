#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::reset(i64 gold_value, i64 food_value, i64 army_value) {
    active = true;
    turn = 0;
    gold = gold_value;
    food = food_value;
    army = army_value;
    buildings.clear();
    raids = 0;
    wins = 0;
    losses = 0;
    alerts = 0;
}

Building *Registry::lookup(const string &build_id) {
    auto found = buildings.find(build_id);
    return found == buildings.end() ? nullptr : &found->second;
}

Building &Registry::add(const string &build_id, const string &kind) {
    Building item = dom_make_building(build_id, kind, turn);
    buildings[build_id] = item;
    return buildings[build_id];
}

vector<Building> Registry::ordered() const {
    vector<Building> result;
    for (const auto &entry : buildings) result.push_back(entry.second);
    return result;
}

int Registry::count() const {
    return static_cast<int>(buildings.size());
}

int Registry::type_count(const string &kind) const {
    int total = 0;
    for (const auto &entry : buildings) {
        if (entry.second.type == kind) total++;
    }
    return total;
}

int Registry::barracks_count() const {
    return type_count("barracks");
}

int Registry::total_levels() const {
    int total = 0;
    for (const auto &entry : buildings) total += entry.second.level;
    return total;
}

Snapshot Registry::snapshot() const {
    Snapshot result;
    result.turn = turn;
    result.gold = gold;
    result.food = food;
    result.army = army;
    result.buildings = ordered();
    result.raids = raids;
    result.wins = wins;
    result.losses = losses;
    result.alerts = alerts;
    return result;
}

void Registry::load(const Snapshot &snap) {
    active = true;
    turn = snap.turn;
    gold = snap.gold;
    food = snap.food;
    army = snap.army;
    raids = snap.raids;
    wins = snap.wins;
    losses = snap.losses;
    alerts = snap.alerts;
    buildings.clear();
    for (const Building &item : snap.buildings) buildings[item.id] = item;
}
