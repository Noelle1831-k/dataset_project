#include "common.hpp"

namespace engine {

i64 floor_div(i64 numerator, i64 denominator) {
    i64 quotient = numerator / denominator;
    const i64 remainder = numerator % denominator;
    if (remainder != 0 && ((remainder < 0) != (denominator < 0))) {
        --quotient;
    }
    return quotient;
}

i64 mean_score(const std::vector<Kingdom>& rows) {
    if (rows.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const Kingdom& kingdom : rows) {
        total += kingdom_score(kingdom);
    }
    return floor_div(total, static_cast<i64>(rows.size()));
}

std::string format_status(const Kingdom& kingdom) {
    return "KINGDOM id=" + kingdom.kid + " name=" + kingdom.name +
           " terrain=" + kingdom.terrain + " farm=" + std::to_string(kingdom.farm) +
           " mine=" + std::to_string(kingdom.mine) +
           " barracks=" + std::to_string(kingdom.barracks) +
           " walls=" + std::to_string(kingdom.walls) +
           " grain=" + std::to_string(kingdom.grain) +
           " gold=" + std::to_string(kingdom.gold) +
           " troops=" + std::to_string(kingdom.troops) +
           " morale=" + std::to_string(kingdom.morale) +
           " wins=" + std::to_string(kingdom.wins) +
           " losses=" + std::to_string(kingdom.losses) +
           " status=" + kingdom.status +
           " score=" + std::to_string(kingdom_score(kingdom));
}

std::vector<std::string> format_report(const Registry& registry, SortOrder order,
                                       i64 limit) {
    const auto board = leaderboard(registry, order, limit);
    std::vector<std::string> lines;
    const std::string sort_name =
        order == SortOrder::Troops ? "troops" : (order == SortOrder::Id ? "id" : "score");
    lines.push_back("REPORT count=" + std::to_string(board.first) +
                    " sort=" + sort_name + " limit=" + std::to_string(limit) +
                    " mean=" + std::to_string(mean_score(board.second)));
    for (std::size_t index = 0; index < board.second.size(); ++index) {
        const Kingdom& kingdom = board.second[index];
        lines.push_back("RANK rank=" + std::to_string(index + 1) +
                        " id=" + kingdom.kid +
                        " score=" + std::to_string(kingdom_score(kingdom)) +
                        " troops=" + std::to_string(kingdom.troops));
    }
    return lines;
}

}  // namespace engine
