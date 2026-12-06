#include "app.hpp"

namespace mutations {

namespace {

std::string pay(Kingdom *kingdom, ll gold, ll wood) {
    if (kingdom->gold < gold || kingdom->wood < wood) {
        return "ERR RESOURCE";
    }
    kingdom->gold -= gold;
    kingdom->wood -= wood;
    return std::string();
}

}  // namespace

std::string add_kingdom(Store &store, const std::string &id, const std::string &name,
                        const std::string &terrain, ll gold, ll food, ll wood, ll army) {
    if (store.find(id) != nullptr) {
        return "ERR DUP";
    }
    if (gold < 0 || food < 0 || wood < 0 || army < 0) {
        return "ERR ARG";
    }
    Kingdom kingdom;
    kingdom.id = id;
    kingdom.name = name;
    kingdom.terrain = terrain;
    kingdom.gold = gold;
    kingdom.food = food;
    kingdom.wood = wood;
    kingdom.army = army;
    store.put(kingdom);
    return "OK ADD " + id;
}

std::string build(Store &store, const std::string &id, const std::string &kind, ll count) {
    Kingdom *kingdom = store.find(id);
    if (kingdom == nullptr) {
        return "ERR NOTFOUND";
    }
    if (!kingdom->alive) {
        return "ERR DEAD";
    }
    if (count < 1) {
        return "ERR ARG";
    }
    ll gold_cost = 0;
    ll wood_cost = 0;
    build_cost(kind, &gold_cost, &wood_cost);
    gold_cost *= count;
    wood_cost *= count;
    std::string failure = pay(kingdom, gold_cost, wood_cost);
    if (!failure.empty()) {
        return failure;
    }
    if (kind == "FARM") {
        kingdom->farms += count;
    } else if (kind == "MINE") {
        kingdom->mines += count;
    } else if (kind == "MILL") {
        kingdom->mills += count;
    } else {
        kingdom->barracks += count;
    }
    return "OK BUILD " + id + " " + kind + " " + std::to_string(count);
}

std::string train(Store &store, const std::string &id, const std::string &unit, ll units) {
    Kingdom *kingdom = store.find(id);
    if (kingdom == nullptr) {
        return "ERR NOTFOUND";
    }
    if (!kingdom->alive) {
        return "ERR DEAD";
    }
    if (units < 1) {
        return "ERR ARG";
    }
    ll gold_cost = 0;
    ll food_cost = 0;
    ll wood_cost = 0;
    ll strength = 0;
    unit_cost(unit, &gold_cost, &food_cost, &wood_cost, &strength);
    gold_cost *= units;
    food_cost *= units;
    wood_cost *= units;
    if (kingdom->gold < gold_cost || kingdom->food < food_cost || kingdom->wood < wood_cost) {
        return "ERR RESOURCE";
    }
    kingdom->gold -= gold_cost;
    kingdom->food -= food_cost;
    kingdom->wood -= wood_cost;
    kingdom->army += strength * units;
    return "OK TRAIN " + id + " " + unit + " " + std::to_string(units);
}

std::string battle(Store &store, const std::string &attacker_id, const std::string &defender_id, ll units) {
    Kingdom *attacker = store.find(attacker_id);
    Kingdom *defender = store.find(defender_id);
    if (attacker == nullptr || defender == nullptr) {
        return "ERR NOTFOUND";
    }
    if (attacker_id == defender_id) {
        return "ERR SELF";
    }
    if (!attacker->alive || !defender->alive) {
        return "ERR DEAD";
    }
    if (units < 1) {
        return "ERR ARG";
    }
    if (attacker->army < units) {
        return "ERR ARMY";
    }
    ll mods[5];
    terrain_mods(attacker->terrain, mods);
    ll attack_power = (units * mods[4]) / 10000;
    ll defense_power = defender->defense();
    store.battles += 1;
    if (attack_power > defense_power) {
        ll lost = (units * 3) / 10;
        attacker->army -= lost > 0 ? lost : 1;
        defender->army = (defender->army * 7) / 10;
        ll loot_gold = defender->gold * 2 / 10;
        ll loot_food = defender->food * 2 / 10;
        ll loot_wood = defender->wood * 2 / 10;
        defender->gold -= loot_gold;
        defender->food -= loot_food;
        defender->wood -= loot_wood;
        attacker->gold += loot_gold;
        attacker->food += loot_food;
        attacker->wood += loot_wood;
        std::string verdict = "WIN";
        if (defender->army <= 0) {
            defender->alive = false;
            attacker->prestige += 100;
            store.conquests += 1;
            verdict = "WIN CONQUER";
        }
        return "OK BATTLE " + attacker_id + " " + defender_id + " " + verdict + " " +
               std::to_string(attack_power) + " " + std::to_string(defense_power);
    }
    attacker->army -= units <= attacker->army ? units : attacker->army;
    defender->army = (defender->army * 85) / 100;
    return "OK BATTLE " + attacker_id + " " + defender_id + " LOSE " +
           std::to_string(attack_power) + " " + std::to_string(defense_power);
}

std::string tick(Store &store, ll turns) {
    if (turns < 1) {
        return "ERR ARG";
    }
    for (ll turn = 0; turn < turns; turn += 1) {
        for (const std::string &kid : store.ids()) {
            Kingdom *kingdom = store.find(kid);
            if (!kingdom->alive) {
                continue;
            }
            ll mods[5];
            terrain_mods(kingdom->terrain, mods);
            kingdom->gold += (kingdom->mines * 5 + 2) * mods[1] / 10000;
            kingdom->food += (kingdom->farms * 6 + 3) * mods[0] / 10000;
            kingdom->wood += (kingdom->mills * 4 + 2) * mods[2] / 10000;
            ll upkeep = kingdom->army / 3;
            if (kingdom->food >= upkeep) {
                kingdom->food -= upkeep;
                continue;
            }
            kingdom->food = 0;
            kingdom->army = (kingdom->army * 9) / 10;
        }
        store.tick += 1;
    }
    return "OK TICK " + std::to_string(store.tick);
}

}  // namespace mutations
