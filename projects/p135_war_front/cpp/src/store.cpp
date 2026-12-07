#include "app.hpp"

World make_world() {
    World world;
    world.initialized = false;
    world.gold = 0;
    world.supply = 0;
    world.turn = 0;
    world.turnLimit = 1;
    world.reserve = 0;
    return world;
}

void init_store(World &world, int gold, int supply, int turnLimit) {
    static const int baseEnemy[SECTOR_COUNT] = {40, 60, 80, 100, 120};
    world.initialized = true;
    world.gold = gold;
    world.supply = supply;
    world.turn = 0;
    world.turnLimit = turnLimit;
    world.reserve = 0;
    world.history.clear();
    world.sectors.clear();
    for (int i = 0; i < SECTOR_COUNT; ++i) {
        Sector sec;
        sec.id = i + 1;
        sec.enemy = baseEnemy[i];
        sec.own = 0;
        world.sectors.push_back(sec);
    }
}

Sector *sector_at(World &world, int sid) {
    if (sid < 1 || sid > SECTOR_COUNT) {
        return nullptr;
    }
    return &world.sectors[static_cast<std::size_t>(sid - 1)];
}

int total_own(const World &world) {
    int total = 0;
    for (const Sector &sec : world.sectors) {
        total += sec.own;
    }
    return total;
}

int total_enemy(const World &world) {
    int total = 0;
    for (const Sector &sec : world.sectors) {
        total += sec.enemy;
    }
    return total;
}

int controlled_count(const World &world) {
    int count = 0;
    for (const Sector &sec : world.sectors) {
        if (sec.own > 0 && sec.enemy == 0) {
            count += 1;
        }
    }
    return count;
}

std::string status_of(const Sector &sec) {
    if (sec.own > 0 && sec.enemy == 0) {
        return "HELD";
    }
    if (sec.own > 0) {
        return "CONTESTED";
    }
    if (sec.enemy > 0) {
        return "ENEMY";
    }
    return "EMPTY";
}

int power_of(const Sector &sec) {
    return sec.own * 2 - sec.enemy;
}

int threat_of(const Sector &sec) {
    return sec.enemy - sec.own * 2;
}
