#include "app.h"

static char RESULT[512];

static int pay(Kingdom *kingdom, ll gold, ll wood) {
    if (kingdom->gold < gold || kingdom->wood < wood) {
        return 0;
    }
    kingdom->gold -= gold;
    kingdom->wood -= wood;
    return 1;
}

const char *mutations_add(Store *store, const char *id, const char *name, const char *terrain,
                          ll gold, ll food, ll wood, ll army) {
    if (store_find(store, id) != NULL) {
        return "ERR DUP";
    }
    if (gold < 0 || food < 0 || wood < 0 || army < 0) {
        return "ERR ARG";
    }
    Kingdom kingdom;
    memset(&kingdom, 0, sizeof(kingdom));
    strcpy(kingdom.id, id);
    strcpy(kingdom.name, name);
    strcpy(kingdom.terrain, terrain);
    kingdom.gold = gold;
    kingdom.food = food;
    kingdom.wood = wood;
    kingdom.army = army;
    kingdom.alive = 1;
    store_put(store, &kingdom);
    snprintf(RESULT, sizeof(RESULT), "OK ADD %s", id);
    return RESULT;
}

const char *mutations_build(Store *store, const char *id, const char *kind, ll count) {
    Kingdom *kingdom = store_find(store, id);
    if (kingdom == NULL) {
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
    if (!pay(kingdom, gold_cost, wood_cost)) {
        return "ERR RESOURCE";
    }
    if (strcmp(kind, "FARM") == 0) {
        kingdom->farms += count;
    } else if (strcmp(kind, "MINE") == 0) {
        kingdom->mines += count;
    } else if (strcmp(kind, "MILL") == 0) {
        kingdom->mills += count;
    } else {
        kingdom->barracks += count;
    }
    snprintf(RESULT, sizeof(RESULT), "OK BUILD %s %s %lld", id, kind, count);
    return RESULT;
}

const char *mutations_train(Store *store, const char *id, const char *unit, ll units) {
    Kingdom *kingdom = store_find(store, id);
    if (kingdom == NULL) {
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
    snprintf(RESULT, sizeof(RESULT), "OK TRAIN %s %s %lld", id, unit, units);
    return RESULT;
}

const char *mutations_battle(Store *store, const char *attacker_id, const char *defender_id, ll units) {
    Kingdom *attacker = store_find(store, attacker_id);
    Kingdom *defender = store_find(store, defender_id);
    if (attacker == NULL || defender == NULL) {
        return "ERR NOTFOUND";
    }
    if (strcmp(attacker_id, defender_id) == 0) {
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
    ll defense_power = kingdom_defense(defender);
    store->battles += 1;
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
        const char *verdict = "WIN";
        if (defender->army <= 0) {
            defender->alive = 0;
            attacker->prestige += 100;
            store->conquests += 1;
            verdict = "WIN CONQUER";
        }
        snprintf(RESULT, sizeof(RESULT), "OK BATTLE %s %s %s %lld %lld", attacker_id, defender_id,
                 verdict, attack_power, defense_power);
        return RESULT;
    }
    attacker->army -= units <= attacker->army ? units : attacker->army;
    defender->army = (defender->army * 85) / 100;
    snprintf(RESULT, sizeof(RESULT), "OK BATTLE %s %s LOSE %lld %lld", attacker_id, defender_id,
             attack_power, defense_power);
    return RESULT;
}

const char *mutations_tick(Store *store, ll turns) {
    if (turns < 1) {
        return "ERR ARG";
    }
    for (ll turn = 0; turn < turns; turn += 1) {
        for (int index = 0; index < store->count; index += 1) {
            Kingdom *kingdom = &store->items[index];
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
        store->tick += 1;
    }
    snprintf(RESULT, sizeof(RESULT), "OK TICK %lld", store->tick);
    return RESULT;
}
