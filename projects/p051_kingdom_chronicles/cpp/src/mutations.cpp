#include "app.hpp"

using namespace std;

static long long battle_power(const Kingdom &realm, long long infantry,
                              long long archer, long long cavalry) {
    long long base = 3 * infantry + 4 * archer + 6 * cavalry;
    return base * (100 + 5 * realm.metallurgy) / 100;
}

static long long defence_power(const Kingdom &realm) {
    long long base = 2 * realm.infantry + 3 * realm.archer
        + 5 * realm.cavalry + 4 * realm.walls + 2 * realm.territory;
    return base * (100 + 5 * realm.metallurgy) / 100;
}

Lines cmd_init(Store &store, History &hist,
               const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return {err("BAD_SYNTAX")};
    }
    string kid = tokens[1];
    if (!valid_id(kid)) {
        return {err("BAD_ARG")};
    }
    vector<long long> values;
    for (size_t i = 2; i < 6; ++i) {
        long long value = 0;
        int status = int_in_range(tokens[i], 0, RESOURCE_CAP, value);
        if (status != PARSE_OK) {
            return {err(status_code(status))};
        }
        values.push_back(value);
    }
    if (store.has(kid)) {
        return {err("DUP_ID")};
    }
    hist.push("INIT", store);
    store.add(Kingdom(kid, values[0], values[1], values[2], values[3]));
    return {"OK INIT " + kid};
}

Lines cmd_build(Store &store, History &hist,
                const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return {err("BAD_SYNTAX")};
    }
    string kid = tokens[1];
    if (!valid_id(kid)) {
        return {err("BAD_ARG")};
    }
    Kingdom *realm = store.find(kid);
    if (realm == NULL) {
        return {err("NO_KINGDOM")};
    }
    string name = keyword(tokens[2]);
    if (!is_building(name)) {
        return {err("BAD_BUILDING")};
    }
    long long qty = 0;
    int status = int_in_range(tokens[3], 1, MAX_BUILDING, qty);
    if (status != PARSE_OK) {
        return {err(status_code(status))};
    }
    if (realm->building_count(name) + qty > MAX_BUILDING) {
        return {err("CAPACITY")};
    }
    long long cost_gold = 0;
    long long cost_wood = 0;
    long long cost_stone = 0;
    building_cost(name, cost_gold, cost_wood, cost_stone);
    long long need_gold = cost_gold * qty;
    long long need_wood = cost_wood * qty;
    long long need_stone = cost_stone * qty;
    if (realm->gold < need_gold || realm->wood < need_wood
            || realm->stone < need_stone) {
        return {err("INSUFFICIENT")};
    }
    hist.push("BUILD", store);
    realm->gold -= need_gold;
    realm->wood -= need_wood;
    realm->stone -= need_stone;
    realm->add_building(name, qty);
    long long total = realm->building_count(name);
    return {"OK BUILD " + kid + " " + name + " " + to_string(total)
            + " gold=" + to_string(realm->gold)
            + " wood=" + to_string(realm->wood)
            + " stone=" + to_string(realm->stone)};
}

Lines cmd_research(Store &store, History &hist,
                   const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return {err("BAD_SYNTAX")};
    }
    string kid = tokens[1];
    if (!valid_id(kid)) {
        return {err("BAD_ARG")};
    }
    Kingdom *realm = store.find(kid);
    if (realm == NULL) {
        return {err("NO_KINGDOM")};
    }
    string tech = keyword(tokens[2]);
    if (!is_tech(tech)) {
        return {err("BAD_TECH")};
    }
    long long level = realm->agriculture;
    if (tech == "metallurgy") {
        level = realm->metallurgy;
    } else if (tech == "logistics") {
        level = realm->logistics;
    }
    if (level >= MAX_TECH) {
        return {err("MAXED")};
    }
    long long need_gold = 20 * (level + 1);
    long long need_stone = 10 * (level + 1);
    if (realm->gold < need_gold || realm->stone < need_stone) {
        return {err("INSUFFICIENT")};
    }
    hist.push("RESEARCH", store);
    realm->gold -= need_gold;
    realm->stone -= need_stone;
    if (tech == "agriculture") {
        realm->agriculture += 1;
    } else if (tech == "metallurgy") {
        realm->metallurgy += 1;
    } else {
        realm->logistics += 1;
    }
    return {"OK RESEARCH " + kid + " " + tech + " level=" + to_string(level + 1)
            + " gold=" + to_string(realm->gold)
            + " stone=" + to_string(realm->stone)};
}

Lines cmd_recruit(Store &store, History &hist,
                  const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return {err("BAD_SYNTAX")};
    }
    string kid = tokens[1];
    if (!valid_id(kid)) {
        return {err("BAD_ARG")};
    }
    Kingdom *realm = store.find(kid);
    if (realm == NULL) {
        return {err("NO_KINGDOM")};
    }
    string name = keyword(tokens[2]);
    if (!is_unit(name)) {
        return {err("BAD_UNIT")};
    }
    long long qty = 0;
    int status = int_in_range(tokens[3], 1, 100, qty);
    if (status != PARSE_OK) {
        return {err(status_code(status))};
    }
    if (name == "cavalry" && realm->barracks == 0) {
        return {err("NO_BARRACKS")};
    }
    if (realm->army() + qty > realm->army_cap()) {
        return {err("CAPACITY")};
    }
    long long cost_gold = 0;
    long long cost_food = 0;
    long long cost_wood = 0;
    unit_cost(name, cost_gold, cost_food, cost_wood);
    long long need_gold = cost_gold * qty;
    long long need_food = cost_food * qty;
    long long need_wood = cost_wood * qty;
    if (realm->gold < need_gold || realm->food < need_food
            || realm->wood < need_wood) {
        return {err("INSUFFICIENT")};
    }
    hist.push("RECRUIT", store);
    realm->gold -= need_gold;
    realm->food -= need_food;
    realm->wood -= need_wood;
    realm->add_units(name, qty);
    return {"OK RECRUIT " + kid + " " + name + " " + to_string(qty)
            + " army=" + to_string(realm->army())
            + " gold=" + to_string(realm->gold)
            + " food=" + to_string(realm->food)
            + " wood=" + to_string(realm->wood)};
}

Lines cmd_attack(Store &store, History &hist,
                 const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return {err("BAD_SYNTAX")};
    }
    string attacker_id = tokens[1];
    string defender_id = tokens[2];
    Kingdom *attacker = store.find(attacker_id);
    Kingdom *defender = store.find(defender_id);
    if (attacker == NULL || defender == NULL) {
        return {err("NO_KINGDOM")};
    }
    if (attacker_id == defender_id) {
        return {err("SAME_KINGDOM")};
    }
    vector<long long> committed;
    for (size_t i = 3; i < 6; ++i) {
        long long amount = 0;
        int status = int_in_range(tokens[i], 0, 1000000, amount);
        if (status != PARSE_OK) {
            return {err(status_code(status))};
        }
        committed.push_back(amount);
    }
    long long total = committed[0] + committed[1] + committed[2];
    if (total < 1) {
        return {err("BAD_ARG")};
    }
    if (attacker->infantry < committed[0] || attacker->archer < committed[1]
            || attacker->cavalry < committed[2]) {
        return {err("UNITS")};
    }
    long long ap = battle_power(*attacker, committed[0], committed[1],
                                committed[2]);
    long long dp = defence_power(*defender);
    hist.push("ATTACK", store);
    attacker->infantry -= committed[0];
    attacker->archer -= committed[1];
    attacker->cavalry -= committed[2];
    long long captured = 0;
    long long loot_gold = 0;
    long long loot_food = 0;
    if (ap > dp) {
        long long old_territory = defender->territory;
        captured = ap / (dp + 1);
        if (captured < 1) {
            captured = 1;
        }
        if (captured > old_territory - 1) {
            captured = old_territory - 1;
        }
        defender->territory -= captured;
        attacker->territory += captured;
        loot_gold = defender->gold * captured / old_territory;
        loot_food = defender->food * captured / old_territory;
        defender->gold -= loot_gold;
        defender->food -= loot_food;
        attacker->gold = bump(attacker->gold, loot_gold);
        attacker->food = bump(attacker->food, loot_food);
        defender->remove_units("infantry",
            defender->infantry * captured / old_territory);
        defender->remove_units("archer",
            defender->archer * captured / old_territory);
        defender->remove_units("cavalry",
            defender->cavalry * captured / old_territory);
    }
    string outcome = ap > dp ? "WIN" : "LOSS";
    return {"BATTLE " + attacker_id + " " + defender_id + " " + outcome
            + " ap=" + to_string(ap) + " dp=" + to_string(dp)
            + " captured=" + to_string(captured)
            + " loot_gold=" + to_string(loot_gold)
            + " loot_food=" + to_string(loot_food)
            + " gold=" + to_string(attacker->gold)
            + " food=" + to_string(attacker->food)};
}

Lines cmd_tick(Store &store, History &hist,
               const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {err("BAD_SYNTAX")};
    }
    long long turns = 0;
    int status = int_in_range(tokens[1], 1, MAX_TURNS, turns);
    if (status != PARSE_OK) {
        return {err(status_code(status))};
    }
    hist.push("TICK", store);
    Lines lines;
    long long starved = 0;
    long long step = 0;
    while (step < turns) {
        step += 1;
        for (size_t i = 0; i < store.realms.size(); ++i) {
            Kingdom *realm = &store.realms[i];
            realm->turn += 1;
            if (realm->turn % 5 == 0 && realm->territory < 25) {
                realm->territory += 1;
            }
            long long gain_gold = 2 + 2 * realm->mines + realm->metallurgy;
            long long gain_food = 3 + 4 * realm->farms + 2 * realm->agriculture;
            long long gain_wood = 2 + 3 * realm->lumberyards;
            long long gain_stone = 1 + 2 * realm->mines;
            realm->gold = bump(realm->gold, gain_gold);
            realm->food = bump(realm->food, gain_food);
            realm->wood = bump(realm->wood, gain_wood);
            realm->stone = bump(realm->stone, gain_stone);
            long long upkeep = realm->army() / 2;
            if (realm->food >= upkeep) {
                realm->food -= upkeep;
                continue;
            }
            long long shortage = upkeep - realm->food;
            realm->food = 0;
            long long target = shortage / 2 + 1;
            long long lost = 0;
            const char *order[3] = {"cavalry", "archer", "infantry"};
            for (int k = 0; k < 3; ++k) {
                if (lost >= target) {
                    break;
                }
                long long take = target - lost;
                if (take > realm->unit_count(order[k])) {
                    take = realm->unit_count(order[k]);
                }
                lost += realm->remove_units(order[k], take);
            }
            if (lost > 0) {
                starved += 1;
                lines.push_back("FAMINE " + realm->kid + " lost="
                                + to_string(lost));
            }
        }
    }
    long long gold_total = 0;
    long long food_total = 0;
    long long army_total = 0;
    for (size_t i = 0; i < store.realms.size(); ++i) {
        gold_total += store.realms[i].gold;
        food_total += store.realms[i].food;
        army_total += store.realms[i].army();
    }
    lines.push_back("OK TICK " + to_string(turns) + " kingdoms="
                    + to_string(store.count()) + " starved="
                    + to_string(starved) + " gold=" + to_string(gold_total)
                    + " food=" + to_string(food_total)
                    + " army=" + to_string(army_total));
    return lines;
}
