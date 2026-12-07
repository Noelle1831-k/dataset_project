#include "app.h"

static long long battle_power(const Kingdom *realm, long long infantry,
                              long long archer, long long cavalry) {
    long long base = 3 * infantry + 4 * archer + 6 * cavalry;
    return base * (100 + 5 * realm->metallurgy) / 100;
}

static long long defence_power(const Kingdom *realm) {
    long long base = 2 * realm->infantry + 3 * realm->archer
        + 5 * realm->cavalry + 4 * realm->walls + 2 * realm->territory;
    return base * (100 + 5 * realm->metallurgy) / 100;
}

void cmd_init(Store *store, History *hist, const Tokens *tokens, Lines *out) {
    if (tokens->count != 6) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    const char *kid = tokens->items[1];
    if (!valid_id(kid)) {
        lines_push_err(out, "BAD_ARG");
        return;
    }
    long long values[4];
    for (int i = 0; i < 4; i += 1) {
        int status = int_in_range(tokens->items[2 + i], 0, RESOURCE_CAP,
                                  &values[i]);
        if (status != PARSE_OK) {
            lines_push_err(out, status_code(status));
            return;
        }
    }
    if (store_has(store, kid)) {
        lines_push_err(out, "DUP_ID");
        return;
    }
    if (store->count >= MAX_KINGDOMS) {
        lines_push_err(out, "CAPACITY");
        return;
    }
    history_push(hist, "INIT", store);
    Kingdom realm;
    kingdom_init(&realm, kid, values[0], values[1], values[2], values[3]);
    store_add(store, &realm);
    lines_pushf(out, "OK INIT %s", kid);
}

void cmd_build(Store *store, History *hist, const Tokens *tokens,
               Lines *out) {
    if (tokens->count != 4) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    const char *kid = tokens->items[1];
    if (!valid_id(kid)) {
        lines_push_err(out, "BAD_ARG");
        return;
    }
    Kingdom *realm = store_find(store, kid);
    if (realm == NULL) {
        lines_push_err(out, "NO_KINGDOM");
        return;
    }
    char name[MAX_TOKEN];
    keyword(tokens->items[2], name, MAX_TOKEN);
    if (!is_building(name)) {
        lines_push_err(out, "BAD_BUILDING");
        return;
    }
    long long qty = 0;
    int status = int_in_range(tokens->items[3], 1, MAX_BUILDING, &qty);
    if (status != PARSE_OK) {
        lines_push_err(out, status_code(status));
        return;
    }
    if (kingdom_building_count(realm, name) + qty > MAX_BUILDING) {
        lines_push_err(out, "CAPACITY");
        return;
    }
    long long cost_gold = 0;
    long long cost_wood = 0;
    long long cost_stone = 0;
    building_cost(name, &cost_gold, &cost_wood, &cost_stone);
    long long need_gold = cost_gold * qty;
    long long need_wood = cost_wood * qty;
    long long need_stone = cost_stone * qty;
    if (realm->gold < need_gold || realm->wood < need_wood
            || realm->stone < need_stone) {
        lines_push_err(out, "INSUFFICIENT");
        return;
    }
    history_push(hist, "BUILD", store);
    realm->gold -= need_gold;
    realm->wood -= need_wood;
    realm->stone -= need_stone;
    kingdom_add_building(realm, name, qty);
    lines_pushf(out, "OK BUILD %s %s %lld gold=%lld wood=%lld stone=%lld",
                kid, name, kingdom_building_count(realm, name),
                realm->gold, realm->wood, realm->stone);
}

void cmd_research(Store *store, History *hist, const Tokens *tokens,
                  Lines *out) {
    if (tokens->count != 3) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    const char *kid = tokens->items[1];
    if (!valid_id(kid)) {
        lines_push_err(out, "BAD_ARG");
        return;
    }
    Kingdom *realm = store_find(store, kid);
    if (realm == NULL) {
        lines_push_err(out, "NO_KINGDOM");
        return;
    }
    char name[MAX_TOKEN];
    keyword(tokens->items[2], name, MAX_TOKEN);
    if (!is_tech(name)) {
        lines_push_err(out, "BAD_TECH");
        return;
    }
    long long level = realm->agriculture;
    if (strcmp(name, "metallurgy") == 0) {
        level = realm->metallurgy;
    } else if (strcmp(name, "logistics") == 0) {
        level = realm->logistics;
    }
    if (level >= MAX_TECH) {
        lines_push_err(out, "MAXED");
        return;
    }
    long long need_gold = 20 * (level + 1);
    long long need_stone = 10 * (level + 1);
    if (realm->gold < need_gold || realm->stone < need_stone) {
        lines_push_err(out, "INSUFFICIENT");
        return;
    }
    history_push(hist, "RESEARCH", store);
    realm->gold -= need_gold;
    realm->stone -= need_stone;
    if (strcmp(name, "agriculture") == 0) {
        realm->agriculture += 1;
    } else if (strcmp(name, "metallurgy") == 0) {
        realm->metallurgy += 1;
    } else {
        realm->logistics += 1;
    }
    lines_pushf(out, "OK RESEARCH %s %s level=%lld gold=%lld stone=%lld",
                kid, name, level + 1, realm->gold, realm->stone);
}

void cmd_recruit(Store *store, History *hist, const Tokens *tokens,
                 Lines *out) {
    if (tokens->count != 4) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    const char *kid = tokens->items[1];
    if (!valid_id(kid)) {
        lines_push_err(out, "BAD_ARG");
        return;
    }
    Kingdom *realm = store_find(store, kid);
    if (realm == NULL) {
        lines_push_err(out, "NO_KINGDOM");
        return;
    }
    char name[MAX_TOKEN];
    keyword(tokens->items[2], name, MAX_TOKEN);
    if (!is_unit(name)) {
        lines_push_err(out, "BAD_UNIT");
        return;
    }
    long long qty = 0;
    int status = int_in_range(tokens->items[3], 1, 100, &qty);
    if (status != PARSE_OK) {
        lines_push_err(out, status_code(status));
        return;
    }
    if (strcmp(name, "cavalry") == 0 && realm->barracks == 0) {
        lines_push_err(out, "NO_BARRACKS");
        return;
    }
    if (kingdom_army(realm) + qty > kingdom_army_cap(realm)) {
        lines_push_err(out, "CAPACITY");
        return;
    }
    long long cost_gold = 0;
    long long cost_food = 0;
    long long cost_wood = 0;
    unit_cost(name, &cost_gold, &cost_food, &cost_wood);
    long long need_gold = cost_gold * qty;
    long long need_food = cost_food * qty;
    long long need_wood = cost_wood * qty;
    if (realm->gold < need_gold || realm->food < need_food
            || realm->wood < need_wood) {
        lines_push_err(out, "INSUFFICIENT");
        return;
    }
    history_push(hist, "RECRUIT", store);
    realm->gold -= need_gold;
    realm->food -= need_food;
    realm->wood -= need_wood;
    kingdom_add_units(realm, name, qty);
    lines_pushf(out, "OK RECRUIT %s %s %lld army=%lld gold=%lld food=%lld "
                "wood=%lld", kid, name, qty, kingdom_army(realm),
                realm->gold, realm->food, realm->wood);
}

void cmd_attack(Store *store, History *hist, const Tokens *tokens,
                Lines *out) {
    if (tokens->count != 6) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    const char *attacker_id = tokens->items[1];
    const char *defender_id = tokens->items[2];
    Kingdom *attacker = store_find(store, attacker_id);
    Kingdom *defender = store_find(store, defender_id);
    if (attacker == NULL || defender == NULL) {
        lines_push_err(out, "NO_KINGDOM");
        return;
    }
    if (strcmp(attacker_id, defender_id) == 0) {
        lines_push_err(out, "SAME_KINGDOM");
        return;
    }
    long long committed[3];
    for (int i = 0; i < 3; i += 1) {
        int status = int_in_range(tokens->items[3 + i], 0, 1000000,
                                  &committed[i]);
        if (status != PARSE_OK) {
            lines_push_err(out, status_code(status));
            return;
        }
    }
    long long total = committed[0] + committed[1] + committed[2];
    if (total < 1) {
        lines_push_err(out, "BAD_ARG");
        return;
    }
    if (attacker->infantry < committed[0] || attacker->archer < committed[1]
            || attacker->cavalry < committed[2]) {
        lines_push_err(out, "UNITS");
        return;
    }
    long long ap = battle_power(attacker, committed[0], committed[1],
                                committed[2]);
    long long dp = defence_power(defender);
    history_push(hist, "ATTACK", store);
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
        kingdom_remove_units(defender, "infantry",
                             defender->infantry * captured / old_territory);
        kingdom_remove_units(defender, "archer",
                             defender->archer * captured / old_territory);
        kingdom_remove_units(defender, "cavalry",
                             defender->cavalry * captured / old_territory);
    }
    const char *outcome = ap > dp ? "WIN" : "LOSS";
    lines_pushf(out, "BATTLE %s %s %s ap=%lld dp=%lld captured=%lld "
                "loot_gold=%lld loot_food=%lld gold=%lld food=%lld",
                attacker_id, defender_id, outcome, ap, dp, captured,
                loot_gold, loot_food, attacker->gold, attacker->food);
}

void cmd_tick(Store *store, History *hist, const Tokens *tokens, Lines *out) {
    if (tokens->count != 2) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    long long turns = 0;
    int status = int_in_range(tokens->items[1], 1, MAX_TURNS, &turns);
    if (status != PARSE_OK) {
        lines_push_err(out, status_code(status));
        return;
    }
    history_push(hist, "TICK", store);
    long long starved = 0;
    long long step = 0;
    while (step < turns) {
        step += 1;
        for (int i = 0; i < store->count; i += 1) {
            Kingdom *realm = &store->realms[i];
            realm->turn += 1;
            if (realm->turn % 5 == 0 && realm->territory < 25) {
                realm->territory += 1;
            }
            long long gain_gold = 2 + 2 * realm->mines + realm->metallurgy;
            long long gain_food = 3 + 4 * realm->farms
                + 2 * realm->agriculture;
            long long gain_wood = 2 + 3 * realm->lumberyards;
            long long gain_stone = 1 + 2 * realm->mines;
            realm->gold = bump(realm->gold, gain_gold);
            realm->food = bump(realm->food, gain_food);
            realm->wood = bump(realm->wood, gain_wood);
            realm->stone = bump(realm->stone, gain_stone);
            long long upkeep = kingdom_army(realm) / 2;
            if (realm->food >= upkeep) {
                realm->food -= upkeep;
                continue;
            }
            long long shortage = upkeep - realm->food;
            realm->food = 0;
            long long target = shortage / 2 + 1;
            long long lost = 0;
            const char *order[3] = {"cavalry", "archer", "infantry"};
            for (int k = 0; k < 3; k += 1) {
                if (lost >= target) {
                    break;
                }
                long long take = target - lost;
                if (take > kingdom_unit_count(realm, order[k])) {
                    take = kingdom_unit_count(realm, order[k]);
                }
                lost += kingdom_remove_units(realm, order[k], take);
            }
            if (lost > 0) {
                starved += 1;
                lines_pushf(out, "FAMINE %s lost=%lld", realm->kid, lost);
            }
        }
    }
    long long gold_total = 0;
    long long food_total = 0;
    long long army_total = 0;
    for (int i = 0; i < store->count; i += 1) {
        gold_total += store->realms[i].gold;
        food_total += store->realms[i].food;
        army_total += kingdom_army(&store->realms[i]);
    }
    lines_pushf(out, "OK TICK %lld kingdoms=%lld starved=%lld gold=%lld "
                "food=%lld army=%lld", turns, store_count(store), starved,
                gold_total, food_total, army_total);
}

void cmd_undo(Store *store, History *hist, const Tokens *tokens, Lines *out) {
    if (tokens->count != 1) {
        lines_push_err(out, "BAD_SYNTAX");
        return;
    }
    if (history_empty(hist)) {
        lines_push_err(out, "EMPTY_HISTORY");
        return;
    }
    char label[16];
    history_undo(hist, store, label, (int)sizeof(label));
    lines_pushf(out, "OK UNDO %s kingdoms=%lld", label, store_count(store));
}
