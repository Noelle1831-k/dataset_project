#include "common.hpp"
using namespace std;
using namespace engine;

RunState engine::freshState(i64 level, i64 hp, i64 ammo, i64 score) {
    RunState state;
    state.initialized = true;
    state.level = level;
    state.hp = hp;
    state.maxHp = hp;
    state.ammo = ammo;
    state.score = score;
    return state;
}

vector<Enemy> engine::spawnEnemies(i64 level) {
    i64 count = 3 + (level >= 5 ? 1 : 0) + (level >= 10 ? 1 : 0);
    vector<Enemy> roster;
    for (i64 index = 1; index <= count; ++index) {
        Enemy enemy;
        enemy.eid = index;
        if (index == count && level % 5 == 0) enemy.kind = "boss";
        else if ((index + level) % 3 == 0) enemy.kind = "elite";
        else enemy.kind = "grunt";
        if (enemy.kind == "grunt") {
            enemy.maxHp = 30 + level * 4;
            enemy.bounty = 20 + level;
        } else if (enemy.kind == "elite") {
            enemy.maxHp = 55 + level * 6;
            enemy.bounty = 45 + level * 2;
        } else {
            enemy.maxHp = 180 + level * 15;
            enemy.bounty = 120 + level * 5;
        }
        enemy.hp = enemy.maxHp;
        enemy.x = (level * 2 + index * 3) % 8;
        enemy.y = (level + index * 5) % 8;
        roster.push_back(enemy);
    }
    return roster;
}

i64 engine::clampInt(i64 value, i64 low, i64 high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

bool engine::directionDelta(const string &name, i64 &dx, i64 &dy) {
    if (name == "north") { dx = 0; dy = 1; return true; }
    if (name == "south") { dx = 0; dy = -1; return true; }
    if (name == "east") { dx = 1; dy = 0; return true; }
    if (name == "west") { dx = -1; dy = 0; return true; }
    return false;
}

bool engine::weaponSpec(const string &name, i64 &base, i64 &cost) {
    if (name == "pistol") { base = 10; cost = 1; return true; }
    if (name == "rifle") { base = 25; cost = 3; return true; }
    if (name == "cannon") { base = 60; cost = 5; return true; }
    return false;
}

bool engine::isAbility(const string &name) {
    return name == "damage" || name == "armor" || name == "magazine";
}

i64 engine::upgradeLevel(const RunState &state, const string &ability) {
    if (ability == "damage") return state.damageLevel;
    if (ability == "armor") return state.armorLevel;
    return state.magLevel;
}

i64 engine::upgradeCost(const string &ability, i64 level) {
    i64 base = ability == "damage" ? 50 : (ability == "armor" ? 40 : 30);
    i64 step = ability == "damage" ? 40 : (ability == "armor" ? 30 : 20);
    return base + step * level;
}

bool engine::applyUpgrade(RunState &state, const string &ability, i64 &newLevel) {
    i64 current = upgradeLevel(state, ability);
    if (current >= 5) return false;
    if (ability == "damage") state.damageLevel = current + 1;
    else if (ability == "armor") state.armorLevel = current + 1;
    else {
        state.magLevel = current + 1;
        state.ammo += 10;
    }
    newLevel = current + 1;
    return true;
}
