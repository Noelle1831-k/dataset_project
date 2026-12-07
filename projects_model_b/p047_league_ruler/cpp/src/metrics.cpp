#include "common.hpp"

namespace engine {

i64 median_points(const std::vector<Team> &teams) {
    std::vector<i64> values;
    for (const Team &team : teams) {
        values.push_back(team.points);
    }
    std::sort(values.begin(), values.end());
    const std::size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    const std::size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::string league_report(const Registry &registry) {
    std::vector<Team> teams;
    i64 total_rating = 0;
    for (const auto &entry : registry.teams) {
        teams.push_back(entry.second);
        total_rating += entry.second.rating;
    }
    const i64 count = static_cast<i64>(teams.size());
    const i64 avg_rating = count == 0 ? 0 : total_rating / count;
    std::sort(teams.begin(), teams.end(), rank_less);
    const std::string leader = teams.empty() ? "NONE" : teams[0].team_id;
    const i64 max_points = teams.empty() ? 0 : teams[0].points;
    std::ostringstream output;
    output << "REPORT teams=" << count
           << " contracts=" << registry.contract_count()
           << " matches=" << registry.matches << " goals=" << registry.goals
           << " avg_rating=" << avg_rating
           << " median_points=" << median_points(teams)
           << " leader=" << leader << " max_points=" << max_points;
    return output.str();
}

std::vector<std::string> team_report(const Registry &registry,
                                     const std::string &team_id) {
    const Team *team = registry.find_team(team_id);
    if (team == nullptr) {
        fail(Status::NotFound);
    }
    std::ostringstream header;
    header << "TEAM id=" << team->team_id << " name=" << team->name
           << " budget=" << team->budget << " rating=" << team->rating
           << " played=" << team->played << " wins=" << team->wins
           << " draws=" << team->draws << " losses=" << team->losses
           << " gf=" << team->goals_for << " ga=" << team->goals_against
           << " gd=" << team->goal_diff() << " points=" << team->points
           << " pos=" << team_position(registry, team_id)
           << " players=" << team->players << " payroll=" << team->payroll;
    std::vector<std::string> lines{header.str()};
    for (const Contract &contract : registry.contracts_for_team(team_id)) {
        std::ostringstream output;
        output << "PLAYER name=" << contract.player_id
               << " salary=" << contract.salary
               << " impact=" << contract.impact;
        lines.push_back(output.str());
    }
    return lines;
}

}  // namespace engine
