#include "app.hpp"

Strategy::Strategy() {
    sid = 0;
    lane = 0;
    power = 0;
    games = 0;
    wins = 0;
    turns = 0;
}

Strategy::Strategy(int sidValue, const std::string &nameValue, int laneValue, int powerValue) {
    sid = sidValue;
    name = nameValue;
    lane = laneValue;
    power = powerValue;
    games = 0;
    wins = 0;
    turns = 0;
}

Snapshot Strategy::snapshot() const {
    Snapshot snap;
    snap.sid = sid;
    snap.name = name;
    snap.lane = lane;
    snap.power = power;
    snap.games = games;
    snap.wins = wins;
    snap.turns = turns;
    return snap;
}

void Strategy::restore(const Snapshot &snap) {
    lane = snap.lane;
    power = snap.power;
    games = snap.games;
    wins = snap.wins;
    turns = snap.turns;
}

Store::Store() {
    lanes = 4;
    capacity = 128;
}

void Store::reset(int laneCount, int cap) {
    lanes = laneCount;
    capacity = cap;
    items.clear();
}

int Store::count() const {
    return static_cast<int>(items.size());
}

bool Store::has(int sid) const {
    return items.find(sid) != items.end();
}

Strategy *Store::get(int sid) {
    std::map<int, Strategy>::iterator it = items.find(sid);
    if (it == items.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::insert(const Strategy &strat) {
    items[strat.sid] = strat;
}

void Store::remove(int sid) {
    items.erase(sid);
}

std::vector<Strategy> Store::ordered() const {
    std::vector<Strategy> result;
    std::map<int, Strategy>::const_iterator it = items.begin();
    for (; it != items.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

long Store::total_power() const {
    long acc = 0;
    std::map<int, Strategy>::const_iterator it = items.begin();
    for (; it != items.end(); ++it) {
        acc += it->second.power;
    }
    return acc;
}
