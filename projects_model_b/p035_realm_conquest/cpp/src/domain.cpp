#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine::domain {
static i64 bonus_for(const string &training, const string &target) {
    static const map<string, map<string, i64>> table = {
        {"plain", {{"plain", 10}, {"forest", -5}, {"hills", 0}, {"marsh", -10}}},
        {"forest", {{"plain", -10}, {"forest", 10}, {"hills", 5}, {"marsh", 0}}},
        {"hills", {{"plain", 0}, {"forest", 5}, {"hills", 10}, {"marsh", -5}}},
        {"marsh", {{"plain", -5}, {"forest", 0}, {"hills", -5}, {"marsh", 10}}},
    };
    return table.at(training).at(target);
}

Realm build_realm(const string &name, i64 gold, i64 food, i64 garrison,
                  const string &terrain) {
    Realm realm;
    realm.name = name;
    realm.gold = gold;
    realm.food = food;
    realm.garrison = garrison;
    realm.terrain = terrain;
    realm.conquered = 0;
    realm.status = "active";
    return realm;
}

Army build_army(const string &ident, const string &realm, i64 troops,
                const string &terrain) {
    Army army;
    army.ident = ident;
    army.realm = realm;
    army.troops = troops;
    army.terrain = terrain;
    army.status = "home";
    return army;
}

i64 attack_power(i64 troops, const string &training, const string &target) {
    return troops * (100 + bonus_for(training, target)) / 100;
}

i64 defence_power(i64 garrison, const string &terrain) {
    i64 bonus = 0;
    if (terrain == "forest") {
        bonus = 15;
    } else if (terrain == "hills") {
        bonus = 25;
    } else if (terrain == "marsh") {
        bonus = 5;
    }
    return garrison * (100 + bonus) / 100;
}

Battle resolve_battle(const Army &army, const Realm &defender) {
    Battle battle;
    battle.attack = attack_power(army.troops, army.terrain, defender.terrain);
    battle.defence = defence_power(defender.garrison, defender.terrain);
    if (battle.attack > battle.defence) {
        battle.victory = true;
        battle.losses = min<i64>(army.troops, defender.garrison / 3 + 1);
        battle.survivors = army.troops - battle.losses;
        battle.loot_gold = defender.gold / 4;
        battle.loot_food = defender.food / 4;
        return battle;
    }
    battle.losses = min<i64>(army.troops, max<i64>(1, army.troops / 4));
    battle.survivors = army.troops - battle.losses;
    battle.defender_losses = min<i64>(defender.garrison, battle.attack * 3 / 1000 + 1);
    return battle;
}

i64 realm_score(const Realm &realm, i64 living) {
    return realm.conquered * 1000 + realm.garrison * 2 + realm.gold / 10 +
           realm.food / 20 + living;
}
}
