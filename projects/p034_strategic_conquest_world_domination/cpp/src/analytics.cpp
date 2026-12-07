#include "app.hpp"

int median(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string global_stats(Game &game) {
    int troops = 0;
    int income = 0;
    int gold = 0;
    std::vector<int> strengths;
    for (const Region &region : game.regions) {
        troops += region.troops;
        income += region.income;
        strengths.push_back(region.troops);
    }
    for (const Faction &faction : game.factions) {
        gold += faction.gold;
    }
    const Region *strongest = &game.regions[0];
    for (const Region &region : game.regions) {
        if (region.troops > strongest->troops ||
            (region.troops == strongest->troops && region.id < strongest->id)) {
            strongest = &region;
        }
    }
    std::string ownerCounts;
    for (size_t index = 0; index < game.factions.size(); ++index) {
        if (index > 0) {
            ownerCounts += ",";
        }
        ownerCounts += game.factions[index].name + ":" + std::to_string(game.factions[index].territories);
    }
    return "STATS turn=" + std::to_string(game.turn) + " regions=" + std::to_string(game.regions.size()) +
        " owned=" + ownerCounts + " troops_total=" + std::to_string(troops) + " income_total=" +
        std::to_string(income) + " gold_total=" + std::to_string(gold) + " median_troops=" +
        std::to_string(median(strengths)) + " strongest=" + strongest->name;
}

std::string evaluation_line(Game &game, const std::string &owner) {
    return score_line(game, owner);
}
