#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const char *kEnemyNames[] = {"grunt", "brute", "wraith", "sentinel", "reaver"};
const char *kStatNames[] = {"atk", "def", "spd"};

}  // namespace

i64 dom_weapon_bonus(const string &weapon) {
    if (weapon == "sword") {
        return 6;
    }
    if (weapon == "axe") {
        return 9;
    }
    if (weapon == "spear") {
        return 4;
    }
    return -1;
}

bool dom_is_stat(const string &stat) {
    for (size_t i = 0; i < 3; i += 1) {
        if (stat == kStatNames[i]) {
            return true;
        }
    }
    return false;
}

i64 dom_wave_size(i64 level) {
    return 6 + level * 2;
}

std::string dom_enemy_name(i64 eid) {
    return kEnemyNames[(eid - 1) % 5];
}

Enemy dom_make_enemy(i64 eid, i64 level) {
    i64 hp = 40 + eid * 7 + level * 5;
    i64 defense = 2 + (eid % 4) + level;
    Enemy enemy{eid, dom_enemy_name(eid), hp, hp, defense, true, 0};
    return enemy;
}

i64 dom_upgrade_cost(i64 level) {
    return 40 + level * 20;
}

i64 dom_resolve_damage(i64 power, const string &weapon, i64 atk_level, i64 defense) {
    i64 raw = power + dom_weapon_bonus(weapon) + atk_level * 2 - defense;
    return raw > 1 ? raw : 1;
}

i64 dom_kill_bonus(i64 max_hp) {
    return 50 + max_hp;
}

i64 dom_hp_pool(i64 level) {
    i64 total = 0;
    for (i64 eid = 1; eid <= dom_wave_size(level); eid += 1) {
        total += 40 + eid * 7 + level * 5;
    }
    return total;
}

}  // namespace engine
