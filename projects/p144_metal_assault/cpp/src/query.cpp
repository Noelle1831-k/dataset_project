#include "app.hpp"

using namespace std;

namespace app {

string soldierReport(World &world, int sid) {
    Soldier *soldier = findSoldier(world, sid);
    if (soldier == nullptr) {
        return err("NOT_FOUND");
    }
    return "SOLDIER id=" + to_string(soldier->id) + " hp=" + to_string(soldier->hp) +
           " ammo=" + to_string(soldier->ammo) + " tier=" + to_string(soldier->tier) +
           " score=" + to_string(soldier->score) + " shots=" + to_string(soldier->shots) +
           " kills=" + to_string(soldier->kills);
}

string enemyReport(World &world, int eid) {
    Enemy *enemy = findEnemy(world, eid);
    if (enemy == nullptr) {
        return err("NOT_FOUND");
    }
    string status = enemy->alive ? "ALIVE" : "DEAD";
    return "ENEMY id=" + to_string(enemy->id) + " hp=" + to_string(enemy->hp) +
           " max=" + to_string(enemy->maxhp) + " threat=" + to_string(enemy->threat) +
           " armor=" + to_string(enemy->armor) + " status=" + status;
}

string listReport(World &world) {
    vector<Enemy> living = livingEnemies(world);
    vector<Enemy> ordered = sortContacts(living);
    string out = "LIST count=" + to_string((int)ordered.size());
    for (int i = 0; i < (int)ordered.size(); i++) {
        Enemy &e = ordered[i];
        out += "\nCONTACT id=" + to_string(e.id) + " hp=" + to_string(e.hp) +
               " threat=" + to_string(e.threat) + " armor=" + to_string(e.armor);
    }
    return out;
}

string stateReport(World &world) {
    int alive = (int)livingEnemies(world).size();
    int kills = squadKills(world);
    int score = squadScore(world);
    return "STATE soldiers=" + to_string((int)world.soldiers.size()) +
           " alive_enemies=" + to_string(alive) +
           " total_enemies=" + to_string((int)world.enemies.size()) +
           " funds=" + to_string(world.funds) + " kills=" + to_string(kills) +
           " score=" + to_string(score);
}

string queryDispatch(World &world, const vector<string> &tokens) {
    if ((int)tokens.size() < 2) {
        return err("ARGS");
    }
    string sub = tokens[1];
    for (char &c : sub) {
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 32);
        }
    }
    if (sub == "SOLDIER") {
        if ((int)tokens.size() != 3) {
            return err("ARGS");
        }
        int sid = 0;
        if (!argInt(tokens, 2, sid)) {
            return err("ARGS");
        }
        return soldierReport(world, sid);
    }
    if (sub == "ENEMY") {
        if ((int)tokens.size() != 3) {
            return err("ARGS");
        }
        int eid = 0;
        if (!argInt(tokens, 2, eid)) {
            return err("ARGS");
        }
        return enemyReport(world, eid);
    }
    if (sub == "LIST") {
        if ((int)tokens.size() != 2) {
            return err("ARGS");
        }
        return listReport(world);
    }
    if (sub == "RANK") {
        if ((int)tokens.size() != 3) {
            return err("ARGS");
        }
        int k = 0;
        if (!argInt(tokens, 2, k)) {
            return err("ARGS");
        }
        if (!inRange(k, 1, 20)) {
            return err("RANGE");
        }
        return rankReport(world, k);
    }
    if (sub == "STATE") {
        if ((int)tokens.size() != 2) {
            return err("ARGS");
        }
        return stateReport(world);
    }
    return err("ARGS");
}

}  // namespace app
