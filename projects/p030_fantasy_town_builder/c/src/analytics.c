#include "app.h"

int analytics_clamp(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int analytics_happiness(const Town *town) {
    int bonus = 0;
    int index = 0;
    while (index < town->count) {
        const TypeInfo *info = type_by_index(town->buildings[index].type);
        bonus += info->happy * town->buildings[index].level;
        index += 1;
    }
    int room = town_capacity(town);
    int penalty = 0;
    if (town->population > room) {
        penalty = (town->population - room) / 2;
    }
    return analytics_clamp(50 + bonus - penalty, 0, 100);
}

TownStats analytics_stats(const Town *town) {
    TownStats stats;
    int total_score = 0;
    int total_level = 0;
    int index = 0;
    while (index < town->count) {
        total_score += ranking_score(town, &town->buildings[index]);
        total_level += town->buildings[index].level;
        index += 1;
    }
    int count = town->count;
    stats.gold = town->gold;
    stats.wood = town->wood;
    stats.mana = town->mana;
    stats.turn = town->turn;
    stats.max_turn = town->max_turn;
    stats.population = town->population;
    stats.happiness = town->happiness;
    stats.peak_pop = town->peak_pop;
    stats.buildings = town->count;
    stats.average_level = count > 0 ? total_level / count : 0;
    stats.total_score = total_score;
    stats.top_score = ranking_best(town);
    stats.quests = 0;
    if (count >= 3) {
        stats.quests += 1;
    }
    if (town->population >= 20) {
        stats.quests += 1;
    }
    if (town->happiness >= 70) {
        stats.quests += 1;
    }
    if (town->turn >= 10) {
        stats.quests += 1;
    }
    if (town->gold >= 200) {
        stats.quests += 1;
    }
    return stats;
}
