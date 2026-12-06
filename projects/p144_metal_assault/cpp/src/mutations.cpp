#include "app.hpp"

using namespace std;

namespace app {

string spawnEnemy(World &world, const vector<string> &tokens) {
    if (!hasArgs(tokens, 4)) {
        return err("ARGS");
    }
    int eid = 0;
    int hp = 0;
    int threat = 0;
    int armor = 0;
    if (!argInt(tokens, 1, eid) || !argInt(tokens, 2, hp)) {
        return err("ARGS");
    }
    if (!argInt(tokens, 3, threat) || !argInt(tokens, 4, armor)) {
        return err("ARGS");
    }
    if (!inRange(eid, 1, 999) || !inRange(hp, 1, 500)) {
        return err("RANGE");
    }
    if (!inRange(threat, 1, 100) || !inRange(armor, 0, 50)) {
        return err("RANGE");
    }
    if (findEnemy(world, eid) != nullptr) {
        return err("DUP_ID");
    }
    world.enemies.push_back(newEnemy(eid, hp, threat, armor));
    return "OK SPAWN enemy=" + to_string(eid) + " hp=" + to_string(hp) +
           " threat=" + to_string(threat) + " armor=" + to_string(armor);
}

string engage(World &world, const vector<string> &tokens) {
    if (!hasArgs(tokens, 3)) {
        return err("ARGS");
    }
    int sid = 0;
    int eid = 0;
    int shots = 0;
    if (!argInt(tokens, 1, sid) || !argInt(tokens, 2, eid)) {
        return err("ARGS");
    }
    if (!argInt(tokens, 3, shots)) {
        return err("ARGS");
    }
    if (!inRange(shots, 1, AMMO_MAX)) {
        return err("RANGE");
    }
    Soldier *soldier = findSoldier(world, sid);
    if (soldier == nullptr) {
        return err("NOT_FOUND");
    }
    Enemy *enemy = findEnemy(world, eid);
    if (enemy == nullptr) {
        return err("NOT_FOUND");
    }
    if (!enemy->alive) {
        return err("DEAD");
    }
    if (shots > soldier->ammo) {
        return err("AMMO");
    }
    int used = 0;
    int total = 0;
    bool killed = false;
    while (used < shots) {
        if (enemy->hp <= 0) {
            break;
        }
        soldier->ammo -= 1;
        soldier->shots += 1;
        used += 1;
        int raw = soldier->tier * 10 - enemy->armor;
        int applied = raw > 0 ? raw : 1;
        if (applied > enemy->hp) {
            applied = enemy->hp;
        }
        enemy->hp -= applied;
        total += applied;
        soldier->score += applied;
        if (enemy->hp == 0) {
            enemy->alive = false;
            soldier->kills += 1;
            soldier->score += enemy->threat * 10;
            killed = true;
            break;
        }
    }
    string status = killed ? "KILLED" : "ACTIVE";
    return "OK ENGAGE soldier=" + to_string(sid) + " enemy=" + to_string(eid) +
           " shots=" + to_string(used) + " damage=" + to_string(total) +
           " enemy_hp=" + to_string(enemy->hp) + " " + status +
           " ammo=" + to_string(soldier->ammo) + " score=" + to_string(soldier->score);
}

string reloadWeapon(World &world, const vector<string> &tokens) {
    if (!hasArgs(tokens, 2)) {
        return err("ARGS");
    }
    int sid = 0;
    int rounds = 0;
    if (!argInt(tokens, 1, sid) || !argInt(tokens, 2, rounds)) {
        return err("ARGS");
    }
    if (!inRange(rounds, 1, AMMO_MAX)) {
        return err("RANGE");
    }
    Soldier *soldier = findSoldier(world, sid);
    if (soldier == nullptr) {
        return err("NOT_FOUND");
    }
    if (soldier->ammo + rounds > AMMO_MAX) {
        return err("AMMO_CAP");
    }
    int cost = rounds * 3;
    if (world.funds < cost) {
        return err("FUNDS");
    }
    world.funds -= cost;
    soldier->ammo += rounds;
    return "OK RELOAD soldier=" + to_string(sid) + " ammo=" + to_string(soldier->ammo) +
           " funds=" + to_string(world.funds);
}

string upgradeWeapon(World &world, const vector<string> &tokens) {
    if (!hasArgs(tokens, 1)) {
        return err("ARGS");
    }
    int sid = 0;
    if (!argInt(tokens, 1, sid)) {
        return err("ARGS");
    }
    Soldier *soldier = findSoldier(world, sid);
    if (soldier == nullptr) {
        return err("NOT_FOUND");
    }
    if (soldier->tier >= MAX_TIER) {
        return err("MAX_TIER");
    }
    int cost = 40 * soldier->tier;
    if (world.funds < cost) {
        return err("FUNDS");
    }
    world.funds -= cost;
    soldier->tier += 1;
    return "OK UPGRADE soldier=" + to_string(sid) + " tier=" + to_string(soldier->tier) +
           " funds=" + to_string(world.funds);
}

}  // namespace app
