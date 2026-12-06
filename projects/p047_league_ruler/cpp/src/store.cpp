#include "app.hpp"

int Team::goal_diff() const {
    return gf - ga;
}

bool team_exists(const State& state, int team_id) {
    return state.teams.find(team_id) != state.teams.end();
}

bool player_exists(const State& state, int player_id) {
    return state.players.find(player_id) != state.players.end();
}

bool team_has_capacity(const State& state) {
    int size = static_cast<int>(state.teams.size());
    return size < LR_MAX_TEAMS;
}

void reset_runtime(State& state) {
    state.wage_bill = 0;
    state.revenue = 0;
    state.goals = 0;
    state.matches = 0;
    state.teams.clear();
    state.players.clear();
}
