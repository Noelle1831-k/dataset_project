#include "common.h"

bool dom_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) return false;
    for (size_t i = 0; i < length; ++i) {
        char c = text[i];
        bool letter = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
        if (!letter && !(c >= '0' && c <= '9') && c != '_') return false;
    }
    return true;
}

bool dom_known_role(const char *role) {
    return strcmp(role, "warrior") == 0 || strcmp(role, "mage") == 0 ||
           strcmp(role, "rogue") == 0 || strcmp(role, "cleric") == 0;
}

bool dom_known_skill(const char *skill) {
    return strcmp(skill, "strike") == 0 || strcmp(skill, "heavy") == 0 ||
           strcmp(skill, "guard") == 0 || strcmp(skill, "heal") == 0;
}

void dom_copy_unit(Unit *dst, const Unit *src) { memcpy(dst, src, sizeof(Unit)); }

Unit dom_make_unit(const char *uid, char side, const char *role, int64_t hp, int64_t atk, int64_t defense, int64_t spd) {
    Unit unit;
    memset(&unit, 0, sizeof(unit));
    snprintf(unit.uid, sizeof(unit.uid), "%s", uid);
    unit.side = side;
    snprintf(unit.role, sizeof(unit.role), "%s", role);
    unit.hp = unit.max_hp = hp;
    unit.atk = atk;
    unit.defense = defense;
    unit.spd = spd;
    return unit;
}

int64_t dom_role_bonus(const Unit *unit) {
    if (strcmp(unit->role, "warrior") == 0) return 20;
    if (strcmp(unit->role, "mage") == 0) return 30;
    if (strcmp(unit->role, "rogue") == 0) return 10;
    if (strcmp(unit->role, "cleric") == 0) return 5;
    return 0;
}

int64_t dom_power(const Unit *unit, const char *skill) {
    int64_t base = unit->atk * (100 + dom_role_bonus(unit)) / 100;
    int64_t modifier = strcmp(skill, "heavy") == 0 ? 180 : 100;
    return base * modifier / 100;
}

int64_t dom_damage(Unit *target, int64_t raw) {
    int64_t damage = raw * 100 / (100 + target->defense);
    if (damage < 1) damage = 1;
    if (target->guard != 0) {
        damage = damage / 2;
        if (damage < 1) damage = 1;
        target->guard = 0;
    }
    target->hp = target->hp > damage ? target->hp - damage : 0;
    return damage;
}

int64_t dom_heal(Unit *target, int64_t amount) {
    int64_t before = target->hp;
    target->hp = target->hp + amount < target->max_hp ? target->hp + amount : target->max_hp;
    return target->hp - before;
}

const char *dom_label(const Unit *unit) {
    if (unit->hp <= 0) return "DOWN";
    return unit->guard != 0 ? "GUARD" : "ACTIVE";
}
