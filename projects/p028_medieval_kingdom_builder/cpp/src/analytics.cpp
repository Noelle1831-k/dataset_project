#include "app.hpp"

long long meanLevel(const Kingdom &kingdom) {
    long long count = static_cast<long long>(kingdom.buildings.size());
    if (count == 0) {
        return 0;
    }
    return levelTotal(kingdom) / count;
}

std::vector<std::string> statsLines(const Kingdom &kingdom) {
    long long score = kingdomScore(kingdom, scoreBuilding);
    long long totalLevels = levelTotal(kingdom);
    long long average = meanLevel(kingdom);
    const Building *top = findTop(kingdom.buildings, scoreBuilding);
    std::string label = top != 0 ? top->name : "-";
    std::vector<std::string> lines;
    lines.push_back("STATS tick=" + std::to_string(kingdom.tick) +
                    " buildings=" + std::to_string(kingdom.buildings.size()) +
                    " score=" + std::to_string(score));
    std::string res = "RES gold=" + std::to_string(kingdom.gold);
    res += " food=" + std::to_string(kingdom.food);
    res += " stone=" + std::to_string(kingdom.stone);
    res += " prestige=" + std::to_string(kingdom.prestige);
    res += " defense=" + std::to_string(kingdom.defense);
    res += " army=" + std::to_string(kingdom.army);
    lines.push_back(res);
    std::string agg = "AGG levels=" + std::to_string(totalLevels);
    agg += " mean_level=" + std::to_string(average);
    agg += " top=" + label;
    lines.push_back(agg);
    std::vector<std::string> types = typeReportLines(kingdom);
    for (std::size_t i = 0; i < types.size(); i += 1) {
        lines.push_back(types[i]);
    }
    lines.push_back("END");
    return lines;
}
