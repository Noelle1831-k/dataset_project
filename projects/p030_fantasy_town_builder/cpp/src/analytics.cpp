#include "app.hpp"
using namespace std;

namespace analytics {

int clamp(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int happinessValue(const store::Town &town) {
    int bonus = 0;
    for (const store::Building &item : town.buildings) {
        const store::TypeInfo *info = store::typeInfo(item.type);
        bonus += info->happy * item.level;
    }
    int room = store::capacity(town);
    int penalty = 0;
    if (town.population > room) {
        penalty = (town.population - room) / 2;
    }
    return clamp(50 + bonus - penalty, 0, 100);
}

TownStats townStats(const store::Town &town) {
    int totalScore = 0;
    int totalLevel = 0;
    for (const store::Building &item : town.buildings) {
        totalScore += ranking::scoreOf(town, item);
        totalLevel += item.level;
    }
    int count = static_cast<int>(town.buildings.size());
    int average = count > 0 ? totalLevel / count : 0;
    int quests = 0;
    if (count >= 3) {
        quests += 1;
    }
    if (town.population >= 20) {
        quests += 1;
    }
    if (town.happiness >= 70) {
        quests += 1;
    }
    if (town.turn >= 10) {
        quests += 1;
    }
    if (town.gold >= 200) {
        quests += 1;
    }
    return {town.gold, town.wood, town.mana, town.turn, town.maxTurn,
            town.population, town.happiness, town.peakPop, count, average,
            totalScore, ranking::bestScore(town), quests};
}

}  // namespace analytics
