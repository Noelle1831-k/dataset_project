#include "app.hpp"

#include <algorithm>

std::vector<std::string> query_team(const State& state, int team_id) {
    std::vector<std::string> lines;
    auto it = state.teams.find(team_id);
    if (it == state.teams.end()) {
        return lines;
    }
    const Team& team = it->second;
    lines.push_back(
        "TEAM id=" + std::to_string(team.team_id) + " name=" + team.name +
        " market=" + std::to_string(team.market) +
        " fanbase=" + std::to_string(team.fanbase) +
        " played=" + std::to_string(team.played) +
        " won=" + std::to_string(team.won) +
        " drawn=" + std::to_string(team.drawn) +
        " lost=" + std::to_string(team.lost) +
        " gf=" + std::to_string(team.gf) +
        " ga=" + std::to_string(team.ga) +
        " gd=" + std::to_string(team.goal_diff()) +
        " points=" + std::to_string(team.points));
    return lines;
}

std::vector<std::string> query_players(const State& state, int team_id, const std::string& role) {
    std::vector<Player> rows;
    for (const auto& entry : state.players) {
        const Player& player = entry.second;
        if (team_id >= 0 && player.team_id != team_id) {
            continue;
        }
        if (!role.empty() && player.role != role) {
            continue;
        }
        rows.push_back(player);
    }
    std::sort(rows.begin(), rows.end(), [](const Player& left, const Player& right) {
        return left.player_id < right.player_id;
    });
    std::vector<std::string> lines;
    lines.push_back("COUNT " + std::to_string(rows.size()));
    for (const Player& player : rows) {
        lines.push_back(
            "PLAYER id=" + std::to_string(player.player_id) +
            " team=" + std::to_string(player.team_id) +
            " name=" + player.name +
            " role=" + player.role +
            " rating=" + std::to_string(player.rating) +
            " salary=" + std::to_string(player.salary));
    }
    return lines;
}

std::vector<std::string> query_standings(const State& state) {
    std::vector<Team> rows = rank_teams(state);
    std::vector<std::string> lines;
    lines.push_back("STANDINGS " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Team& team = rows[i];
        lines.push_back(
            "ROW rank=" + std::to_string(i + 1) +
            " team=" + std::to_string(team.team_id) +
            " name=" + team.name +
            " played=" + std::to_string(team.played) +
            " points=" + std::to_string(team.points) +
            " gd=" + std::to_string(team.goal_diff()) +
            " gf=" + std::to_string(team.gf));
    }
    return lines;
}

std::vector<std::string> query_top(const State& state, int limit) {
    std::vector<Player> rows = rank_players(state, limit);
    std::vector<std::string> lines;
    lines.push_back("TOP " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Player& player = rows[i];
        lines.push_back(
            "RANK " + std::to_string(i + 1) +
            " id=" + std::to_string(player.player_id) +
            " name=" + player.name +
            " team=" + std::to_string(player.team_id) +
            " rating=" + std::to_string(player.rating) +
            " salary=" + std::to_string(player.salary));
    }
    return lines;
}
