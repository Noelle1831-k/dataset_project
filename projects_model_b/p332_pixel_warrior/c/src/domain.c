#include "common.h"

int64_t dom_weapon_bonus(const char *weapon) {
    if (strcmp(weapon, "sword") == 0) {
        return 6;
    }
    if (strcmp(weapon, "axe") == 0) {
        return 9;
    }
    if (strcmp(weapon, "spear") == 0) {
        return 4;
    }
    return -1;
}

bool dom_is_stat(const char *stat) {
    return strcmp(stat, "atk") == 0 || strcmp(stat, "def") == 0 || strcmp(stat, "spd") == 0;
}

int64_t dom_wave_size(int64_t level) {
    return 6 + level * 2;
}

const char *dom_enemy_name(int64_t eid) {
    static const char *names[5] = {"grunt", "brute", "wraith", "sentinel", "reaver"};
    return names[(eid - 1) % 5];
}

Enemy dom_make_enemy(int64_t eid, int64_t level) {
    Enemy enemy;
    int64_t hp = 40 + eid * 7 + level * 5;
    memset(&enemy, 0, sizeof(enemy));
    enemy.id = eid;
    snprintf(enemy.name, sizeof(enemy.name), "%s", dom_enemy_name(eid));
    enemy.hp = hp;
    enemy.max_hp = hp;
    enemy.def = 2 + (eid % 4) + level;
    enemy.damage = 0;
    enemy.alive = true;
    return enemy;
}

int64_t dom_upgrade_cost(int64_t level) {
    return 40 + level * 20;
}

int64_t dom_resolve_damage(int64_t power, const char *weapon, int64_t atk_level, int64_t defense) {
    int64_t raw = power + dom_weapon_bonus(weapon) + atk_level * 2 - defense;
    return raw > 1 ? raw : 1;
}

int64_t dom_kill_bonus(int64_t max_hp) {
    return 50 + max_hp;
}

int64_t dom_hp_pool(int64_t level) {
    int64_t total = 0;
    for (int64_t eid = 1; eid <= dom_wave_size(level); eid += 1) {
        total += 40 + eid * 7 + level * 5;
    }
    return total;
}
