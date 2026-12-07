#include "app.hpp"

using namespace std;

Fighter makeFighter(int fid, const string &team, int hp, int atk, int armor, int speed) {
    Fighter unit;
    unit.id = fid;
    unit.team = team;
    unit.maxhp = hp;
    unit.hp = hp;
    unit.atk = atk;
    unit.armor = armor;
    unit.speed = speed;
    unit.zone = 1;
    unit.score = 0;
    unit.elims = 0;
    unit.guards = 0;
    return unit;
}

Store::Store() {
    reset();
}

void Store::reset() {
    mode = "-";
    tick = 0;
    budget = 0;
    flag = 0;
    redCaps = 0;
    blueCaps = 0;
    totalDmg = 0;
    fighters.clear();
}

Fighter *Store::find(int fid) {
    for (size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].id == fid) {
            return &fighters[i];
        }
    }
    return nullptr;
}

bool Store::append(const Fighter &unit) {
    if ((int)fighters.size() >= CAPACITY) {
        return false;
    }
    fighters.push_back(unit);
    return true;
}

int Store::aliveCount(const string &team) const {
    int total = 0;
    for (size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].hp > 0 && fighters[i].team == team) {
            total += 1;
        }
    }
    return total;
}

int Store::teamScore(const string &team) const {
    int total = 0;
    for (size_t i = 0; i < fighters.size(); i += 1) {
        if (fighters[i].team == team) {
            total += fighters[i].score;
        }
    }
    return total;
}

Snapshot Store::snapshot() const {
    Snapshot snap;
    snap.mode = mode;
    snap.tick = tick;
    snap.budget = budget;
    snap.flag = flag;
    snap.redCaps = redCaps;
    snap.blueCaps = blueCaps;
    snap.totalDmg = totalDmg;
    snap.fighters = fighters;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    mode = snap.mode;
    tick = snap.tick;
    budget = snap.budget;
    flag = snap.flag;
    redCaps = snap.redCaps;
    blueCaps = snap.blueCaps;
    totalDmg = snap.totalDmg;
    fighters = snap.fighters;
}
