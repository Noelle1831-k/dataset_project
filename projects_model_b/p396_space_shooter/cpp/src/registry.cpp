#include "common.hpp"

namespace engine {
void Registry::reset(const Ship& next) {
    ship = next;
    enemies.clear();
    spawned = 0;
    initialized = true;
}

bool Registry::add(const Enemy& enemy) {
    if (enemies.count(enemy.ident) != 0) return false;
    enemies[enemy.ident] = enemy;
    spawned += 1;
    return true;
}

Enemy *Registry::lookup(const std::string& ident) {
    auto found = enemies.find(ident);
    return found == enemies.end() ? nullptr : &found->second;
}

const Enemy *Registry::lookup(const std::string& ident) const {
    auto found = enemies.find(ident);
    return found == enemies.end() ? nullptr : &found->second;
}

std::vector<Enemy> Registry::ordered() const {
    std::vector<Enemy> rows;
    for (const auto& item : enemies) rows.push_back(item.second);
    return rows;
}

std::vector<Enemy> Registry::active_enemies() const {
    std::vector<Enemy> rows;
    for (const auto& item : enemies) {
        if (item.second.status == "active") rows.push_back(item.second);
    }
    return rows;
}

std::pair<i64, i64> Registry::counters() const {
    i64 active = 0;
    for (const auto& item : enemies) {
        if (item.second.status == "active") active += 1;
    }
    return {active, spawned - active};
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.ship = ship;
    snap.enemies = enemies;
    snap.spawned = spawned;
    snap.initialized = initialized;
    return snap;
}

void Registry::restore(const Snapshot& snap) {
    ship = snap.ship;
    enemies = snap.enemies;
    spawned = snap.spawned;
    initialized = snap.initialized;
}
}  // namespace engine
