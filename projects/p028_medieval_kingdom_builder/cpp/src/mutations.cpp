#include "app.hpp"

bool canPay(const Kingdom &kingdom, long long gold, long long food, long long stone) {
    bool okGold = kingdom.gold >= gold;
    bool okFood = kingdom.food >= food;
    bool okStone = kingdom.stone >= stone;
    return okGold && okFood && okStone;
}

void pay(Kingdom &kingdom, long long gold, long long food, long long stone) {
    kingdom.gold -= gold;
    kingdom.food -= food;
    kingdom.stone -= stone;
}

std::string build(Kingdom &kingdom, const std::string &name, const std::string &kind) {
    if (kingdom.buildings.size() >= static_cast<std::size_t>(MAX_BUILDINGS)) {
        return "RANGE";
    }
    const long long *cost = costOf(kind);
    if (cost == 0) {
        return "ARG";
    }
    if (!canPay(kingdom, cost[0], cost[1], cost[2])) {
        return "RESOURCE";
    }
    pay(kingdom, cost[0], cost[1], cost[2]);
    Building building;
    building.name = name;
    building.kind = kind;
    building.level = 1;
    building.invGold = cost[0];
    building.invFood = cost[1];
    building.invStone = cost[2];
    addBuilding(kingdom, building);
    return "";
}

void upgradeCost(const Building &building, long long &gold, long long &food, long long &stone) {
    const long long *base = costOf(building.kind);
    gold = base[0] * building.level;
    food = base[1] * building.level;
    stone = base[2] * building.level;
}

std::string upgrade(Kingdom &kingdom, const std::string &name) {
    int index = findBuilding(kingdom, name);
    if (index < 0) {
        return "MISSING";
    }
    Building &building = kingdom.buildings[index];
    if (building.level >= MAX_LEVEL) {
        return "MAXLEVEL";
    }
    long long gold = 0;
    long long food = 0;
    long long stone = 0;
    upgradeCost(building, gold, food, stone);
    if (!canPay(kingdom, gold, food, stone)) {
        return "RESOURCE";
    }
    pay(kingdom, gold, food, stone);
    building.invGold += gold;
    building.invFood += food;
    building.invStone += stone;
    building.level += 1;
    return "";
}

std::string demolish(Kingdom &kingdom, const std::string &name) {
    int index = findBuilding(kingdom, name);
    if (index < 0) {
        return "MISSING";
    }
    Building building = removeBuildingAt(kingdom, index);
    kingdom.gold += building.invGold / 2;
    kingdom.food += building.invFood / 2;
    kingdom.stone += building.invStone / 2;
    return "";
}

void advanceOne(Kingdom &kingdom) {
    kingdom.tick += 1;
    for (std::size_t i = 0; i < kingdom.buildings.size(); i += 1) {
        Building &building = kingdom.buildings[i];
        const long long *out = yieldOf(building.kind);
        kingdom.gold += out[0] * building.level;
        kingdom.food += out[1] * building.level;
        kingdom.stone += out[2] * building.level;
        kingdom.prestige += out[3] * building.level;
        kingdom.defense += out[4] * building.level;
        kingdom.army += out[5] * building.level;
    }
    long long upkeep = levelTotal(kingdom) + kingdom.army / 5;
    kingdom.food -= upkeep;
    if (kingdom.food < 0) {
        kingdom.food = 0;
        kingdom.prestige = clampNonneg(kingdom.prestige - 2);
    }
    long long current = kingdom.tick;
    if (current % 7 == 0) {
        kingdom.food += 12 + 4 * countKind(kingdom, "farm");
    }
    if (current % 11 == 0) {
        long long threat = 8 + (current / 11) * 3;
        if (kingdom.defense >= threat) {
            kingdom.prestige += 5;
        } else {
            kingdom.gold = kingdom.gold / 2;
            kingdom.prestige = clampNonneg(kingdom.prestige - 3);
        }
    }
    if (kingdom.gold < 0) {
        kingdom.gold = 0;
    }
}

void tick(Kingdom &kingdom, long long count) {
    for (long long step = 0; step < count; step += 1) {
        advanceOne(kingdom);
    }
}
