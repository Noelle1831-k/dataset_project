#include "app.hpp"

const char *const TYPE_NAMES[5] = {"castle", "farm", "market", "mine", "barracks"};

const long long COST_TABLE[5][3] = {
    {40, 0, 30},
    {10, 0, 5},
    {20, 0, 10},
    {25, 5, 0},
    {15, 10, 5},
};

const long long YIELD_TABLE[5][6] = {
    {0, 0, 0, 6, 4, 0},
    {0, 8, 0, 0, 0, 0},
    {7, 0, 0, 0, 0, 0},
    {0, 0, 6, 0, 0, 0},
    {0, 0, 0, 0, 0, 3},
};

void initKingdom(Kingdom &kingdom, long long gold, long long food, long long stone) {
    kingdom.gold = gold;
    kingdom.food = food;
    kingdom.stone = stone;
    kingdom.prestige = 0;
    kingdom.defense = 0;
    kingdom.army = 0;
    kingdom.tick = 0;
    kingdom.buildings.clear();
    kingdom.history.clear();
}

const long long *costOf(const std::string &kind) {
    int index = typeIndex(kind);
    if (index < 0) {
        return 0;
    }
    return COST_TABLE[index];
}

const long long *yieldOf(const std::string &kind) {
    int index = typeIndex(kind);
    if (index < 0) {
        return 0;
    }
    return YIELD_TABLE[index];
}

int findBuilding(const Kingdom &kingdom, const std::string &name) {
    for (std::size_t i = 0; i < kingdom.buildings.size(); i += 1) {
        if (kingdom.buildings[i].name == name) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool addBuilding(Kingdom &kingdom, const Building &building) {
    if (kingdom.buildings.size() >= static_cast<std::size_t>(MAX_BUILDINGS)) {
        return false;
    }
    kingdom.buildings.push_back(building);
    return true;
}

Building removeBuildingAt(Kingdom &kingdom, int index) {
    Building copy = kingdom.buildings[index];
    kingdom.buildings.erase(kingdom.buildings.begin() + index);
    return copy;
}

long long levelTotal(const Kingdom &kingdom) {
    long long total = 0;
    for (std::size_t i = 0; i < kingdom.buildings.size(); i += 1) {
        total += kingdom.buildings[i].level;
    }
    return total;
}

long long countKind(const Kingdom &kingdom, const std::string &kind) {
    long long count = 0;
    for (std::size_t i = 0; i < kingdom.buildings.size(); i += 1) {
        if (kingdom.buildings[i].kind == kind) {
            count += 1;
        }
    }
    return count;
}

int kindOrder(const std::string &kind) {
    int index = typeIndex(kind);
    if (index < 0) {
        return 5;
    }
    return index;
}
