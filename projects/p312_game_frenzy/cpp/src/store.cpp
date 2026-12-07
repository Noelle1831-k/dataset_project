#include "app.hpp"

Fighter::Fighter()
    : fid(), hp(0), maxHp(0), atk(0), defense(0), energy(0), score(0), kills(0), alive(false) {}

Fighter::Fighter(const std::string &id, long long h, long long a, long long d)
    : fid(id), hp(h), maxHp(h), atk(a), defense(d), energy(100), score(0), kills(0), alive(true) {}

Fighter Fighter::clone() const {
    Fighter twin(fid, hp, atk, defense);
    twin.maxHp = maxHp;
    twin.energy = energy;
    twin.score = score;
    twin.kills = kills;
    twin.alive = alive;
    return twin;
}

World::World() {
    points = START_POINTS;
    unlocked.push_back("blade");
}

void World::clear() {
    fighters.clear();
    snapshots.clear();
    points = START_POINTS;
    unlocked.clear();
    unlocked.push_back("blade");
}

Fighter *World::find(const std::string &fid) {
    for (std::size_t index = 0; index < fighters.size(); index += 1) {
        if (fighters[index].fid == fid) {
            return &fighters[index];
        }
    }
    return nullptr;
}

bool World::add(const Fighter &fighter) {
    if (static_cast<long long>(fighters.size()) >= MAX_FIGHTERS) {
        return false;
    }
    fighters.push_back(fighter);
    return true;
}

bool World::owns(const std::string &weapon) const {
    for (std::size_t index = 0; index < unlocked.size(); index += 1) {
        if (unlocked[index] == weapon) {
            return true;
        }
    }
    return false;
}

void World::unlock(const std::string &weapon) {
    if (!owns(weapon)) {
        unlocked.push_back(weapon);
    }
}

const std::map<std::string, Weapon> &weapons() {
    static const std::map<std::string, Weapon> table = {
        {"blade", Weapon{10000, 10, 0}},
        {"spear", Weapon{12500, 18, 8}},
        {"axe", Weapon{15000, 25, 12}},
        {"cannon", Weapon{20000, 40, 20}},
    };
    return table;
}
