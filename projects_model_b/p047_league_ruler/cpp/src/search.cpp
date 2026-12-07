#include "common.hpp"

namespace engine {

std::vector<std::string> filter_teams(const Registry &registry, i64 min_points,
                                      i64 max_budget) {
    std::vector<Team> rows;
    for (const auto &entry : registry.teams) {
        const Team &team = entry.second;
        if (team.points >= min_points && team.budget <= max_budget) {
            rows.push_back(team);
        }
    }
    std::sort(rows.begin(), rows.end(), rank_less);
    std::vector<std::string> lines;
    lines.push_back("FILTER count=" + std::to_string(rows.size()));
    for (const Team &team : rows) {
        std::ostringstream output;
        output << "TEAM id=" << team.team_id << " points=" << team.points
               << " gd=" << team.goal_diff() << " budget=" << team.budget;
        lines.push_back(output.str());
    }
    return lines;
}

std::vector<std::string> leaderboard(const Registry &registry, i64 limit) {
    std::vector<Team> rows;
    for (const auto &entry : registry.teams) {
        rows.push_back(entry.second);
    }
    std::sort(rows.begin(), rows.end(), rank_less);
    const i64 count = std::min<i64>(limit, static_cast<i64>(rows.size()));
    std::vector<std::string> lines;
    lines.push_back("LEADERBOARD count=" + std::to_string(count));
    for (i64 index = 0; index < count; ++index) {
        const Team &team = rows[static_cast<std::size_t>(index)];
        std::ostringstream output;
        output << "RANK pos=" << index + 1 << " id=" << team.team_id
               << " points=" << team.points << " gd=" << team.goal_diff();
        lines.push_back(output.str());
    }
    return lines;
}

i64 team_position(const Registry &registry, const std::string &team_id) {
    std::vector<Team> rows;
    for (const auto &entry : registry.teams) {
        rows.push_back(entry.second);
    }
    std::sort(rows.begin(), rows.end(), rank_less);
    for (std::size_t index = 0; index < rows.size(); ++index) {
        if (rows[index].team_id == team_id) {
            return static_cast<i64>(index) + 1;
        }
    }
    return 0;
}

}  // namespace engine
