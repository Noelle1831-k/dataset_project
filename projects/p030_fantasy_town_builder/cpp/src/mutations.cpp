#include "app.hpp"
#include <algorithm>
using namespace std;

namespace mutations {

int build(store::Town &town, int id, const string &typeKey, int slot) {
    if (id <= 0 || id > 999999) {
        return ARG;
    }
    if (store::typeIndex(typeKey) < 0) {
        return TYPE;
    }
    if (slot < 1 || slot > MAX_SLOTS) {
        return SLOT;
    }
    if (store::findById(town, id) != nullptr ||
        store::findBySlot(town, slot) != nullptr) {
        return DUP;
    }
    const store::TypeInfo *info = store::typeInfo(typeKey);
    store::Cost cost{info->gold, info->wood, info->mana};
    if (!store::canAfford(town, cost)) {
        return RESOURCE;
    }
    town.gold -= cost.gold;
    town.wood -= cost.wood;
    town.mana -= cost.mana;
    store::Building item{id, typeKey, slot, 1};
    town.buildings.push_back(item);
    sort(town.buildings.begin(), town.buildings.end(),
         [](const store::Building &left, const store::Building &right) {
             return left.id < right.id;
         });
    return OK;
}

int upgrade(store::Town &town, int id) {
    store::Building *item = store::findById(town, id);
    if (item == nullptr) {
        return NOTFOUND;
    }
    if (item->level >= MAX_LEVEL) {
        return MAXLEVEL;
    }
    const store::TypeInfo *info = store::typeInfo(item->type);
    store::Cost cost = store::scaleCost(*info, item->level + 1);
    if (!store::canAfford(town, cost)) {
        return RESOURCE;
    }
    town.gold -= cost.gold;
    town.wood -= cost.wood;
    town.mana -= cost.mana;
    item->level += 1;
    return OK;
}

DemolishResult demolish(store::Town &town, int id) {
    store::Building *item = store::findById(town, id);
    if (item == nullptr) {
        return {NOTFOUND, 0};
    }
    store::Cost spent = store::totalSpent(*item);
    int refundGold = spent.gold / 2;
    int refundWood = spent.wood / 2;
    int refundMana = spent.mana / 2;
    for (size_t index = 0; index < town.buildings.size(); ++index) {
        if (town.buildings[index].id == id) {
            town.buildings.erase(town.buildings.begin() + index);
            break;
        }
    }
    town.gold += refundGold;
    town.wood += refundWood;
    town.mana += refundMana;
    return {OK, refundGold + refundWood + refundMana};
}

TickResult tick(store::Town &town, int turns) {
    if (turns <= 0 || turns > 1000) {
        return {ARG, store::Town()};
    }
    if (town.turn + turns > town.maxTurn) {
        return {LIMIT, store::Town()};
    }
    store::Town trial = store::cloneTown(town);
    for (int step = 0; step < turns; ++step) {
        trial.happiness = analytics::happinessValue(trial);
        if (trial.happiness >= 60 && trial.population < store::capacity(trial)) {
            trial.population += 1;
        } else if (trial.happiness < 40 && trial.population > 1) {
            trial.population -= 1;
        }
        trial.happiness = analytics::happinessValue(trial);
        int upkeep = 0;
        int grossGold = 0;
        int grossMana = 0;
        for (const store::Building &item : trial.buildings) {
            const store::TypeInfo *info = store::typeInfo(item.type);
            upkeep += item.level;
            grossGold += info->outGold * item.level;
            grossMana += info->outMana * item.level;
        }
        if (trial.wood < upkeep) {
            return {RESOURCE, store::Town()};
        }
        int multiplier = 50 + trial.happiness;
        trial.gold += grossGold * multiplier / 100;
        trial.mana += grossMana;
        trial.wood -= upkeep;
        trial.turn += 1;
        if (trial.population > trial.peakPop) {
            trial.peakPop = trial.population;
        }
    }
    town.gold = trial.gold;
    town.wood = trial.wood;
    town.mana = trial.mana;
    town.turn = trial.turn;
    town.population = trial.population;
    town.happiness = trial.happiness;
    town.peakPop = trial.peakPop;
    return {OK, trial};
}

}  // namespace mutations
