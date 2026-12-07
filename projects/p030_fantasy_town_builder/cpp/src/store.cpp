#include "app.hpp"
using namespace std;

namespace store {

static const TypeInfo TABLE[5] = {
    {"house", 40, 20, 0, 2, 0, 1, 3, 30},
    {"shop", 60, 15, 10, 6, 0, 0, 0, 45},
    {"tavern", 50, 25, 5, 4, 0, 2, 0, 50},
    {"shrine", 30, 10, 30, 0, 5, 3, 0, 60},
    {"park", 20, 30, 0, 0, 0, 4, 0, 25},
};

void resetTown(Town &town, int gold, int wood, int mana, int maxTurn) {
    town.initialized = true;
    town.gold = gold;
    town.wood = wood;
    town.mana = mana;
    town.turn = 0;
    town.maxTurn = maxTurn;
    town.population = BASE_POPULATION;
    town.happiness = 50;
    town.peakPop = BASE_POPULATION;
    town.buildings.clear();
}

Town cloneTown(const Town &town) {
    Town copy = town;
    return copy;
}

int typeIndex(const string &name) {
    for (int index = 0; index < 5; ++index) {
        if (TABLE[index].name == name) {
            return index;
        }
    }
    return -1;
}

string typeName(int index) {
    if (index < 0 || index >= 5) {
        return "";
    }
    return TABLE[index].name;
}

const TypeInfo *typeInfo(const string &name) {
    int index = typeIndex(name);
    return typeInfo(index);
}

const TypeInfo *typeInfo(int index) {
    if (index < 0 || index >= 5) {
        return nullptr;
    }
    return &TABLE[index];
}

Building *findById(Town &town, int id) {
    for (size_t index = 0; index < town.buildings.size(); ++index) {
        if (town.buildings[index].id == id) {
            return &town.buildings[index];
        }
    }
    return nullptr;
}

const Building *findById(const Town &town, int id) {
    for (size_t index = 0; index < town.buildings.size(); ++index) {
        if (town.buildings[index].id == id) {
            return &town.buildings[index];
        }
    }
    return nullptr;
}

Building *findBySlot(Town &town, int slot) {
    for (size_t index = 0; index < town.buildings.size(); ++index) {
        if (town.buildings[index].slot == slot) {
            return &town.buildings[index];
        }
    }
    return nullptr;
}

int capacity(const Town &town) {
    int total = BASE_POPULATION;
    for (const Building &item : town.buildings) {
        int index = typeIndex(item.type);
        total += typeInfo(index)->housing * item.level;
    }
    return total;
}

Cost totalSpent(const Building &item) {
    const TypeInfo *info = typeInfo(item.type);
    int factor = item.level * (item.level + 1) / 2;
    return {info->gold * factor, info->wood * factor, info->mana * factor};
}

Cost scaleCost(const TypeInfo &info, int factor) {
    return {info.gold * factor, info.wood * factor, info.mana * factor};
}

bool canAfford(const Town &town, const Cost &cost) {
    return town.gold >= cost.gold && town.wood >= cost.wood &&
           town.mana >= cost.mana;
}

}  // namespace store
