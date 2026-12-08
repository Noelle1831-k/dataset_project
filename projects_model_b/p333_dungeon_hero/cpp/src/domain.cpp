#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> engine::kClasses = {"knight", "rogue", "mage"};
const vector<string> engine::kStatuses = {"active", "wounded", "fallen"};
const vector<string> engine::kActions = {"attack", "guard", "search", "rest"};
const vector<string> engine::kSorts = {"score", "gold", "hp"};
const map<string, pair<i64, i64>> engine::kLimits = {
    {"hp", {1, 9999}}, {"atk", {0, 999}}, {"def", {0, 999}},
    {"gold", {0, 9999}}, {"floor", {1, 99}}};

bool engine::dom_valid_id(const string &id) {
    if (id.empty() || id.size() > 12) {
        return false;
    }
    for (char ch : id) {
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

LifeStatus engine::dom_status_for(i64 hp, i64 max_hp) {
    if (hp <= 0) {
        return LifeStatus::Fallen;
    }
    if (hp * 3 <= max_hp) {
        return LifeStatus::Wounded;
    }
    return LifeStatus::Active;
}

string engine::dom_status_name(LifeStatus status) {
    if (status == LifeStatus::Fallen) {
        return "fallen";
    }
    return status == LifeStatus::Wounded ? "wounded" : "active";
}

bool engine::dom_parse_status(const string &text, LifeStatus &status) {
    if (text == "active") {
        status = LifeStatus::Active;
        return true;
    }
    if (text == "wounded") {
        status = LifeStatus::Wounded;
        return true;
    }
    if (text == "fallen") {
        status = LifeStatus::Fallen;
        return true;
    }
    return false;
}

i64 engine::dom_score(const Hero &hero) {
    return hero.hp * 3 + hero.atk * 7 + hero.def * 4 + hero.gold * 2
        + hero.floor * 15 + hero.kills * 20 + hero.turns * 5;
}

void engine::dom_refresh(Hero &hero) {
    if (hero.hp < 0) {
        hero.hp = 0;
    }
    if (hero.hp > 9999) {
        hero.hp = 9999;
    }
    hero.status = dom_status_for(hero.hp, hero.max_hp);
    hero.score = dom_score(hero);
}

Hero engine::dom_make(const string &id, const string &cls, i64 hp, i64 atk,
                      i64 def, i64 gold, i64 floor) {
    Hero hero;
    hero.id = id;
    hero.cls = cls;
    hero.hp = hp;
    hero.max_hp = hp;
    hero.atk = atk;
    hero.def = def;
    hero.gold = gold;
    hero.floor = floor;
    dom_refresh(hero);
    return hero;
}
