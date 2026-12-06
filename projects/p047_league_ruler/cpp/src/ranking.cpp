#include "app.hpp"

#include <algorithm>

namespace {

bool team_before(const Team& left, const Team& right) {
    if (left.points != right.points) {
        return left.points > right.points;
    }
    if (left.goal_diff() != right.goal_diff()) {
        return left.goal_diff() > right.goal_diff();
    }
    if (left.gf != right.gf) {
        return left.gf > right.gf;
    }
    return left.team_id < right.team_id;
}

bool player_before(const Player& left, const Player& right) {
    if (left.rating != right.rating) {
        return left.rating > right.rating;
    }
    if (left.salary != right.salary) {
        return left.salary < right.salary;
    }
    return left.player_id < right.player_id;
}

}

std::vector<Team> rank_teams(const State& state) {
    std::vector<Team> teams;
    for (const auto& entry : state.teams) {
        teams.push_back(entry.second);
    }
    std::sort(teams.begin(), teams.end(), team_before);
    return teams;
}

std::vector<Player> rank_players(const State& state, int limit) {
    std::vector<Player> players;
    if (limit < 0) {
        return players;
    }
    for (const auto& entry : state.players) {
        players.push_back(entry.second);
    }
    std::sort(players.begin(), players.end(), player_before);
    if (limit < static_cast<int>(players.size())) {
        players.resize(limit);
    }
    return players;
}

const Team* leader(const State& state) {
    std::vector<Team> clubs = rank_teams(state);
    if (clubs.empty()) {
        return nullptr;
    }
    return &state.teams.at(clubs.front().team_id);
}
