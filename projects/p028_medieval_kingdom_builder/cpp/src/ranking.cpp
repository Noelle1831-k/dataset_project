#include "app.hpp"

long long buildingBase(const std::string &kind) {
    const long long *out = yieldOf(kind);
    if (out == 0) {
        return 0;
    }
    long long value = 2 * out[0] + 2 * out[1] + 2 * out[2];
    value += 5 * out[3] + 3 * out[4] + 4 * out[5];
    return value;
}

long long scoreBuilding(const Building &building) {
    long long base = buildingBase(building.kind);
    return base * building.level + 3 * building.level * building.level;
}

std::vector<Building> ranked(const Kingdom &kingdom) {
    std::vector<Building> rows = kingdom.buildings;
    std::sort(rows.begin(), rows.end(), [](const Building &a, const Building &b) {
        long long scoreA = scoreBuilding(a);
        long long scoreB = scoreBuilding(b);
        if (scoreA != scoreB) {
            return scoreA > scoreB;
        }
        return a.name < b.name;
    });
    return rows;
}

std::vector<std::string> rankLines(const Kingdom &kingdom, long long limit, Scorer scorer) {
    std::vector<Building> rows = ranked(kingdom);
    std::vector<std::string> lines;
    long long position = 1;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (position > limit) {
            break;
        }
        std::string line = "RANK " + std::to_string(position) + " " + rows[i].name;
        line += " " + rows[i].kind;
        line += " L" + std::to_string(rows[i].level);
        line += " score=" + std::to_string(scorer(rows[i]));
        lines.push_back(line);
        position += 1;
    }
    long long shown = static_cast<long long>(lines.size());
    lines.push_back("END shown=" + std::to_string(shown) + " total=" + std::to_string(rows.size()));
    return lines;
}

long long kingdomScore(const Kingdom &kingdom, Scorer scorer) {
    long long total = kingdom.gold + 2 * kingdom.food + 2 * kingdom.stone;
    total += 10 * kingdom.prestige + 4 * kingdom.defense + 3 * kingdom.army;
    for (std::size_t i = 0; i < kingdom.buildings.size(); i += 1) {
        total += scorer(kingdom.buildings[i]);
    }
    return total;
}
