#include "app.hpp"

OwnerTotals owner_totals(Game &game, const std::string &owner) {
    Faction *faction = get_faction(game, owner);
    if (faction == nullptr) {
        return {false, owner, 0, 0, 0, 0, 0, 0};
    }
    int defense = 0;
    for (const Region &region : game.regions) {
        if (region.owner == owner) {
            defense += region.defense;
        }
    }
    int score = faction->territories * 120 + faction->troops * 3 + faction->income * 9 +
        defense * 2 + faction->gold / 2;
    return {true, owner, faction->gold, faction->territories, faction->troops, faction->income, defense, score};
}

std::vector<OwnerTotals> ranked_owners(Game &game) {
    std::vector<OwnerTotals> rows;
    const std::string owners[3] = {"P1", "A1", "A2"};
    for (const std::string &owner : owners) {
        OwnerTotals row = owner_totals(game, owner);
        if (row.valid) {
            rows.push_back(row);
        }
    }
    std::sort(rows.begin(), rows.end(), [](const OwnerTotals &left, const OwnerTotals &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.territories != right.territories) {
            return left.territories > right.territories;
        }
        return left.owner < right.owner;
    });
    return rows;
}

std::vector<std::string> ranking_lines(Game &game, int limit) {
    std::vector<OwnerTotals> rows = ranked_owners(game);
    std::vector<std::string> lines;
    lines.push_back("RANK count=" + std::to_string(rows.size()));
    int position = 1;
    for (const OwnerTotals &row : rows) {
        if (position > limit) {
            break;
        }
        lines.push_back("R pos=" + std::to_string(position) + " owner=" + row.owner +
                        " score=" + std::to_string(row.score) + " territories=" +
                        std::to_string(row.territories) + " troops=" + std::to_string(row.troops));
        position += 1;
    }
    return lines;
}

std::string score_line(Game &game, const std::string &owner) {
    OwnerTotals row = owner_totals(game, owner);
    if (!row.valid) {
        return "";
    }
    return "EVAL owner=" + owner + " score=" + std::to_string(row.score) + " territories=" +
        std::to_string(row.territories) + " troops=" + std::to_string(row.troops) + " income=" +
        std::to_string(row.income) + " gold=" + std::to_string(row.gold);
}
