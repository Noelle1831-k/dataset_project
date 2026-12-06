#include "app.hpp"

using namespace std;

namespace app {

Soldier newSoldier(int sid) {
    Soldier s;
    s.id = sid;
    s.hp = 100;
    s.ammo = AMMO_MAX;
    s.tier = 1;
    s.score = 0;
    s.shots = 0;
    s.kills = 0;
    return s;
}

Enemy newEnemy(int eid, int hp, int threat, int armor) {
    Enemy e;
    e.id = eid;
    e.hp = hp;
    e.maxhp = hp;
    e.threat = threat;
    e.armor = armor;
    e.alive = true;
    return e;
}

World makeWorld(int n, int funds) {
    World world;
    world.inited = true;
    world.funds = funds;
    for (int i = 0; i < n; i++) {
        world.soldiers.push_back(newSoldier(i + 1));
    }
    return world;
}

World emptyWorld() {
    World world;
    world.inited = false;
    world.funds = 0;
    return world;
}

Soldier *findSoldier(World &world, int sid) {
    for (int i = 0; i < (int)world.soldiers.size(); i++) {
        if (world.soldiers[i].id == sid) {
            return &world.soldiers[i];
        }
    }
    return nullptr;
}

Enemy *findEnemy(World &world, int eid) {
    for (int i = 0; i < (int)world.enemies.size(); i++) {
        if (world.enemies[i].id == eid) {
            return &world.enemies[i];
        }
    }
    return nullptr;
}

Snapshot snapshot(const World &world) {
    Snapshot snap;
    snap.funds = world.funds;
    snap.soldiers = world.soldiers;
    snap.enemies = world.enemies;
    return snap;
}

void restore(World &world, const Snapshot &snap) {
    world.funds = snap.funds;
    world.soldiers = snap.soldiers;
    world.enemies = snap.enemies;
}

vector<Enemy> livingEnemies(const World &world) {
    vector<Enemy> result;
    for (int i = 0; i < (int)world.enemies.size(); i++) {
        if (world.enemies[i].alive) {
            result.push_back(world.enemies[i]);
        }
    }
    return result;
}

int squadKills(const World &world) {
    int total = 0;
    for (int i = 0; i < (int)world.soldiers.size(); i++) {
        total += world.soldiers[i].kills;
    }
    return total;
}

int squadScore(const World &world) {
    int total = 0;
    for (int i = 0; i < (int)world.soldiers.size(); i++) {
        total += world.soldiers[i].score;
    }
    return total;
}

}  // namespace app
