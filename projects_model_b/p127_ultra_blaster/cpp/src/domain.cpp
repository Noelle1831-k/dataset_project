#include "common.hpp"

using namespace std;

namespace engine {

bool validIdentifier(const string &text) {
    if (text.empty() || text.size() > 12) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z'))) {
        return false;
    }
    for (char ch : text) {
        bool ordinary = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ordinary) {
            return false;
        }
    }
    return true;
}

i64 weaponFactor(const string &weapon) {
    if (weapon == "mk2") {
        return 13;
    }
    if (weapon == "mk3") {
        return 16;
    }
    return 10;
}

World buildWorld(const string &callsign, const string &weapon, i64 hull,
                 i64 shield, i64 energy, i64 credits) {
    World world;
    world.callsign = callsign;
    world.weapon = weapon;
    world.hull = hull;
    world.shield = shield;
    world.energy = energy;
    world.credits = credits;
    world.tick = 0;
    world.score = 0;
    world.gameover = false;
    return world;
}

Enemy buildEnemy(const string &id, i64 hull, i64 threat, i64 bounty) {
    Enemy enemy;
    enemy.id = id;
    enemy.hull = hull;
    enemy.maxHull = hull;
    enemy.threat = threat;
    enemy.bounty = bounty;
    return enemy;
}

string enemyState(const Enemy &enemy) {
    return enemy.hull > 0 ? "alive" : "destroyed";
}

DamageResult absorbDamage(i64 shield, i64 hull, i64 damage) {
    if (damage <= shield) {
        return DamageResult{shield - damage, hull};
    }
    return DamageResult{0, max<i64>(0, hull - (damage - shield))};
}

vector<Enemy> cloneEnemies(const vector<Enemy> &enemies) {
    vector<Enemy> result;
    result.reserve(enemies.size());
    for (const Enemy &enemy : enemies) {
        result.push_back(enemy);
    }
    return result;
}

}  // namespace engine
