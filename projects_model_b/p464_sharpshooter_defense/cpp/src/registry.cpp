#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset(i64 health, int limit) {
    inited = health > 0;
    baseHp = health;
    maxTicks = limit;
    ticks = 0;
    snipers.clear();
    enemies.clear();
    eliminated = 0;
    breached = 0;
}

bool Registry::hasId(const string& ident) const {
    return snipers.find(ident) != snipers.end() ||
           enemies.find(ident) != enemies.end();
}

void Registry::addSniper(const Sniper& sniper) {
    snipers[sniper.ident] = sniper;
}

void Registry::addEnemy(const Enemy& enemy) {
    enemies[enemy.ident] = enemy;
}

Sniper* Registry::findSniper(const string& ident) {
    auto found = snipers.find(ident);
    return found == snipers.end() ? nullptr : &found->second;
}

Enemy* Registry::findEnemy(const string& ident) {
    auto found = enemies.find(ident);
    return found == enemies.end() ? nullptr : &found->second;
}

int Registry::activeEnemyCount() const {
    int count = 0;
    for (const auto& entry : enemies) {
        if (entry.second.active) {
            count += 1;
        }
    }
    return count;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.inited = inited;
    snap.baseHp = baseHp;
    snap.maxTicks = maxTicks;
    snap.ticks = ticks;
    snap.snipers = snipers;
    snap.enemies = enemies;
    snap.eliminated = eliminated;
    snap.breached = breached;
    return snap;
}

void Registry::restore(const Snapshot& snap) {
    inited = snap.inited;
    baseHp = snap.baseHp;
    maxTicks = snap.maxTicks;
    ticks = snap.ticks;
    snipers = snap.snipers;
    enemies = snap.enemies;
    eliminated = snap.eliminated;
    breached = snap.breached;
}
