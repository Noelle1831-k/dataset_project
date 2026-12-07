#include "app.hpp"

std::string stateLine(const Kingdom &kingdom, long long score) {
    std::string line = "STATE tick=" + std::to_string(kingdom.tick);
    line += " gold=" + std::to_string(kingdom.gold);
    line += " food=" + std::to_string(kingdom.food);
    line += " stone=" + std::to_string(kingdom.stone);
    line += " prestige=" + std::to_string(kingdom.prestige);
    line += " defense=" + std::to_string(kingdom.defense);
    line += " army=" + std::to_string(kingdom.army);
    line += " buildings=" + std::to_string(kingdom.buildings.size());
    line += " score=" + std::to_string(score);
    return line;
}

std::vector<std::string> listLines(const Kingdom &kingdom, Scorer scorer) {
    std::vector<Building> rows = kingdom.buildings;
    std::sort(rows.begin(), rows.end(), [](const Building &a, const Building &b) {
        return a.name < b.name;
    });
    std::vector<std::string> lines;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        std::string line = "LIST " + rows[i].name + " " + rows[i].kind;
        line += " L" + std::to_string(rows[i].level);
        line += " score=" + std::to_string(scorer(rows[i]));
        lines.push_back(line);
    }
    lines.push_back("END count=" + std::to_string(rows.size()));
    return lines;
}

const Building *findTop(const std::vector<Building> &rows, Scorer scorer) {
    const Building *best = 0;
    long long bestScore = -1;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        long long value = scorer(rows[i]);
        if (value > bestScore) {
            best = &rows[i];
            bestScore = value;
        } else if (value == bestScore && best != 0 && rows[i].name < best->name) {
            best = &rows[i];
        }
    }
    return best;
}

std::vector<std::string> typeReportLines(const Kingdom &kingdom) {
    std::vector<Building> rows = kingdom.buildings;
    std::sort(rows.begin(), rows.end(), [](const Building &a, const Building &b) {
        return kindOrder(a.kind) < kindOrder(b.kind);
    });
    std::vector<std::string> lines;
    std::size_t index = 0;
    while (index < rows.size()) {
        std::string kind = rows[index].kind;
        long long count = 0;
        long long levels = 0;
        std::size_t cursor = index;
        while (cursor < rows.size() && rows[cursor].kind == kind) {
            count += 1;
            levels += rows[cursor].level;
            cursor += 1;
        }
        std::string line = "TYPE " + kind + " count=" + std::to_string(count);
        line += " levels=" + std::to_string(levels);
        lines.push_back(line);
        index = cursor;
    }
    return lines;
}
