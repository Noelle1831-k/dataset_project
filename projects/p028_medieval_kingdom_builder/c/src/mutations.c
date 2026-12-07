#include "app.h"

bool can_pay(const Kingdom *kingdom, long long gold, long long food, long long stone) {
    bool ok_gold = kingdom->gold >= gold;
    bool ok_food = kingdom->food >= food;
    bool ok_stone = kingdom->stone >= stone;
    return ok_gold && ok_food && ok_stone;
}

void pay(Kingdom *kingdom, long long gold, long long food, long long stone) {
    kingdom->gold -= gold;
    kingdom->food -= food;
    kingdom->stone -= stone;
}

const char *build(Kingdom *kingdom, const char *name, const char *kind) {
    if (kingdom->count >= MAX_BUILDINGS) {
        return "RANGE";
    }
    const long long *cost = cost_of(kind);
    if (cost == NULL) {
        return "ARG";
    }
    if (!can_pay(kingdom, cost[0], cost[1], cost[2])) {
        return "RESOURCE";
    }
    pay(kingdom, cost[0], cost[1], cost[2]);
    Building building;
    memset(&building, 0, sizeof(building));
    strncpy(building.name, name, sizeof(building.name) - 1);
    strncpy(building.kind, kind, sizeof(building.kind) - 1);
    building.level = 1;
    building.inv_gold = cost[0];
    building.inv_food = cost[1];
    building.inv_stone = cost[2];
    if (!add_building(kingdom, &building)) {
        return "RANGE";
    }
    return NULL;
}

void upgrade_cost(const Building *building, long long *gold, long long *food, long long *stone) {
    const long long *base = cost_of(building->kind);
    *gold = base[0] * building->level;
    *food = base[1] * building->level;
    *stone = base[2] * building->level;
}

const char *upgrade(Kingdom *kingdom, const char *name) {
    int index = find_building(kingdom, name);
    if (index < 0) {
        return "MISSING";
    }
    Building *building = &kingdom->buildings[index];
    if (building->level >= MAX_LEVEL) {
        return "MAXLEVEL";
    }
    long long gold = 0;
    long long food = 0;
    long long stone = 0;
    upgrade_cost(building, &gold, &food, &stone);
    if (!can_pay(kingdom, gold, food, stone)) {
        return "RESOURCE";
    }
    pay(kingdom, gold, food, stone);
    building->inv_gold += gold;
    building->inv_food += food;
    building->inv_stone += stone;
    building->level += 1;
    return NULL;
}

const char *demolish(Kingdom *kingdom, const char *name) {
    int index = find_building(kingdom, name);
    if (index < 0) {
        return "MISSING";
    }
    Building building;
    if (!remove_building_at(kingdom, index, &building)) {
        return "MISSING";
    }
    kingdom->gold += building.inv_gold / 2;
    kingdom->food += building.inv_food / 2;
    kingdom->stone += building.inv_stone / 2;
    return NULL;
}

void advance_one(Kingdom *kingdom) {
    kingdom->tick += 1;
    int i = 0;
    while (i < kingdom->count) {
        Building *building = &kingdom->buildings[i];
        const long long *out = yield_of(building->kind);
        kingdom->gold += out[0] * building->level;
        kingdom->food += out[1] * building->level;
        kingdom->stone += out[2] * building->level;
        kingdom->prestige += out[3] * building->level;
        kingdom->defense += out[4] * building->level;
        kingdom->army += out[5] * building->level;
        i += 1;
    }
    long long upkeep = level_total(kingdom) + kingdom->army / 5;
    kingdom->food -= upkeep;
    if (kingdom->food < 0) {
        kingdom->food = 0;
        kingdom->prestige = clamp_nonneg(kingdom->prestige - 2);
    }
    long long current = kingdom->tick;
    if (current % 7 == 0) {
        kingdom->food += 12 + 4 * count_kind(kingdom, "farm");
    }
    if (current % 11 == 0) {
        long long threat = 8 + (current / 11) * 3;
        if (kingdom->defense >= threat) {
            kingdom->prestige += 5;
        } else {
            kingdom->gold = kingdom->gold / 2;
            kingdom->prestige = clamp_nonneg(kingdom->prestige - 3);
        }
    }
    if (kingdom->gold < 0) {
        kingdom->gold = 0;
    }
}

void tick(Kingdom *kingdom, long long count) {
    long long step = 0;
    while (step < count) {
        advance_one(kingdom);
        step += 1;
    }
}
