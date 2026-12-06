#include "app.hpp"

namespace {

void change_fanbase(Team& team, long long delta) {
    long long next = team.fanbase + delta;
    team.fanbase = next > 0 ? next : 0;
}

}

std::string create_team(State& state, int team_id, const std::string& name, int market) {
    if (!state.initialized) {
        return "NO_INIT";
    }
    if (team_exists(state, team_id)) {
        return "EXISTS";
    }
    if (!team_has_capacity(state)) {
        return "LIMIT";
    }
    Team team;
    team.team_id = team_id;
    team.name = name;
    team.market = market;
    team.fanbase = market * 1000LL;
    state.teams.emplace(team_id, team);
    return "";
}

std::string sign_player(State& state, int player_id, int team_id, const std::string& name,
                        const std::string& role, int rating, long long salary) {
    if (!state.initialized) {
        return "NO_INIT";
    }
    if (player_exists(state, player_id)) {
        return "EXISTS";
    }
    if (!team_exists(state, team_id)) {
        return "NOT_FOUND";
    }
    if (static_cast<int>(state.players.size()) >= LR_MAX_PLAYERS) {
        return "LIMIT";
    }
    if (salary > state.budget) {
        return "BUDGET";
    }
    if (state.wage_bill + salary > state.wage_cap) {
        return "WAGE_CAP";
    }
    state.budget -= salary;
    state.wage_bill += salary;
    Player player;
    player.player_id = player_id;
    player.team_id = team_id;
    player.name = name;
    player.role = role;
    player.rating = rating;
    player.salary = salary;
    state.players.emplace(player_id, player);
    return "";
}

std::string record_match(State& state, int home_id, int away_id, int home_goals, int away_goals) {
    if (!state.initialized) {
        return "NO_INIT";
    }
    auto home_it = state.teams.find(home_id);
    if (home_it == state.teams.end()) {
        return "NOT_FOUND";
    }
    auto away_it = state.teams.find(away_id);
    if (away_it == state.teams.end()) {
        return "NOT_FOUND";
    }
    if (home_id == away_id) {
        return "SELF_MATCH";
    }
    Team& home = home_it->second;
    Team& away = away_it->second;
    long long revenue = home.market * 1500LL + home.fanbase * 3LL
                        + (home_goals + away_goals) * 200LL;
    if (home_goals > away_goals) {
        revenue += 800;
        change_fanbase(home, home.market * 50LL + home_goals * 20LL);
        change_fanbase(away, -away.market * 10LL);
    } else if (home_goals == away_goals) {
        revenue += 300;
        change_fanbase(home, home.market * 10LL);
        change_fanbase(away, away.market * 10LL);
    } else {
        change_fanbase(home, -home.market * 20LL);
        change_fanbase(away, away.market * 30LL + away_goals * 10LL);
    }
    home.played += 1;
    away.played += 1;
    home.gf += home_goals;
    home.ga += away_goals;
    away.gf += away_goals;
    away.ga += home_goals;
    state.goals += home_goals + away_goals;
    if (home_goals > away_goals) {
        home.won += 1;
        away.lost += 1;
        home.points += 3;
    } else if (home_goals == away_goals) {
        home.drawn += 1;
        away.drawn += 1;
        home.points += 1;
        away.points += 1;
    } else {
        home.lost += 1;
        away.won += 1;
        away.points += 3;
    }
    state.matches += 1;
    state.revenue += revenue;
    state.budget += revenue;
    return "";
}

std::string update_player(State& state, int player_id, int rating, long long salary) {
    if (!state.initialized) {
        return "NO_INIT";
    }
    auto it = state.players.find(player_id);
    if (it == state.players.end()) {
        return "NOT_FOUND";
    }
    Player& player = it->second;
    long long delta = salary - player.salary;
    if (delta > state.budget) {
        return "BUDGET";
    }
    long long next_bill = state.wage_bill - player.salary + salary;
    if (next_bill > state.wage_cap) {
        return "WAGE_CAP";
    }
    state.budget -= delta;
    state.wage_bill = next_bill;
    player.rating = rating;
    player.salary = salary;
    return "";
}

std::string release_player(State& state, int player_id) {
    if (!state.initialized) {
        return "NO_INIT";
    }
    auto it = state.players.find(player_id);
    if (it == state.players.end()) {
        return "NOT_FOUND";
    }
    long long salary = it->second.salary;
    state.players.erase(it);
    state.budget += salary;
    state.wage_bill -= salary;
    return "";
}

std::string apply_op(State& state, const Operation& op) {
    if (op.kind == "TEAM") {
        return create_team(state, op.p1, op.name, op.p2);
    }
    if (op.kind == "SIGN") {
        return sign_player(state, op.p1, op.p2, op.name, op.role, op.p3, op.amount);
    }
    if (op.kind == "MATCH") {
        return record_match(state, op.p1, op.p2, op.p3, op.p4);
    }
    if (op.kind == "UPDATE") {
        return update_player(state, op.p1, op.p3, op.amount);
    }
    if (op.kind == "RELEASE") {
        return release_player(state, op.p1);
    }
    return "ARG";
}
