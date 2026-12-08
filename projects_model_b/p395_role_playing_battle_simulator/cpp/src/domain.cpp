#include "common.hpp"
using namespace std;
using namespace engine;

static i64 bonus_for(const string &role) {
    if (role == "warrior") return 20;
    if (role == "mage") return 30;
    if (role == "rogue") return 10;
    if (role == "cleric") return 5;
    return 0;
}

bool engine::valid_identifier(const string &text) {
    if (text.empty() || text.size() > 16) return false;
    for (char c : text) {
        unsigned char value = static_cast<unsigned char>(c);
        if (!isalnum(value) && c != '_') return false;
    }
    return true;
}

bool engine::known_role(const string &role) {
    return role == "warrior" || role == "mage" || role == "rogue" || role == "cleric";
}

bool engine::known_skill(const string &skill) {
    return skill == "strike" || skill == "heavy" || skill == "guard" || skill == "heal";
}

Unit engine::make_unit(const string &uid, const string &side, const string &role,
                       i64 hp, i64 atk, i64 defense, i64 spd) {
    return Unit{uid, side, role, hp, hp, atk, defense, spd, 0, 0};
}

i64 engine::role_bonus(const Unit &unit) { return bonus_for(unit.role); }

i64 engine::effective_power(const Unit &unit, const string &skill) {
    i64 base = unit.atk * (100 + role_bonus(unit)) / 100;
    return base * (skill == "heavy" ? 180 : 100) / 100;
}

i64 engine::apply_damage(Unit &target, i64 raw) {
    i64 damage = max<i64>(1, raw * 100 / (100 + target.defense));
    if (target.guard != 0) {
        damage = max<i64>(1, damage / 2);
        target.guard = 0;
    }
    target.hp = max<i64>(0, target.hp - damage);
    return damage;
}

i64 engine::apply_heal(Unit &target, i64 amount) {
    i64 before = target.hp;
    target.hp = min(target.max_hp, target.hp + amount);
    return target.hp - before;
}

string engine::unit_label(const Unit &unit) {
    if (unit.hp <= 0) return "DOWN";
    if (unit.guard != 0) return "GUARD";
    return "ACTIVE";
}
