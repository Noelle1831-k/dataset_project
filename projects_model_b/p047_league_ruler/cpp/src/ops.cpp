#include "common.hpp"

namespace engine {

std::string OperationEngine::register_team(const Params &params) {
    ensure_keys(params, {"id", "name", "budget", "rating"});
    const std::string team_id = require_ident(params, "id", 8);
    const std::string name = require_ident(params, "name", 12);
    const i64 budget = require_int(params, "budget", MIN_BUDGET, MAX_BUDGET);
    const i64 rating = require_int(params, "rating", 0, MAX_RATING);
    Team team;
    team.team_id = team_id;
    team.name = name;
    team.budget = budget;
    team.rating = rating;
    registry_->add_team(team);
    std::ostringstream output;
    output << "OK TEAM id=" << team_id << " name=" << name
           << " budget=" << budget << " rating=" << rating;
    return output.str();
}

std::string OperationEngine::sign_contract(const Params &params) {
    ensure_keys(params, {"team", "player", "salary", "impact"});
    const std::string team_id = require_ident(params, "team", 8);
    const std::string player_id = require_ident(params, "player", 8);
    const i64 salary = require_int(params, "salary", 0, 100000);
    const i64 impact = require_int(params, "impact", 0, 100);
    Team *team = registry_->find_team(team_id);
    if (team == nullptr) {
        fail(Status::NotFound);
    }
    if (registry_->contracts.count(player_id) != 0) {
        fail(Status::Duplicate);
    }
    if (team->players >= MAX_PLAYERS_PER_TEAM) {
        fail(Status::Policy);
    }
    if (salary > team->budget) {
        fail(Status::Policy);
    }
    Contract contract;
    contract.player_id = player_id;
    contract.team_id = team_id;
    contract.salary = salary;
    contract.impact = impact;
    registry_->add_contract(contract);
    std::ostringstream output;
    output << "OK CONTRACT team=" << team_id << " player=" << player_id
           << " salary=" << salary << " impact=" << impact
           << " budget=" << team->budget << " rating=" << team->rating;
    return output.str();
}

std::string OperationEngine::play_match(const Params &params) {
    ensure_keys(params, {"home", "away", "hg", "ag"});
    const std::string home_id = require_ident(params, "home", 8);
    const std::string away_id = require_ident(params, "away", 8);
    const i64 home_goals = require_int(params, "hg", 0, MAX_GOALS);
    const i64 away_goals = require_int(params, "ag", 0, MAX_GOALS);
    if (home_id == away_id) {
        fail(Status::Policy);
    }
    Team *home = registry_->find_team(home_id);
    Team *away = registry_->find_team(away_id);
    if (home == nullptr || away == nullptr) {
        fail(Status::NotFound);
    }
    if (registry_->matches >= MAX_MATCHES) {
        fail(Status::Policy);
    }
    const std::string result = outcome(home_goals, away_goals);
    const std::pair<i64, i64> income =
        match_income(home_goals, away_goals, result);
    record_score(*home, home_goals, away_goals);
    record_score(*away, away_goals, home_goals);
    home->budget += income.first;
    away->budget += income.second;
    registry_->record_match(home_goals + away_goals);
    std::ostringstream output;
    output << "OK MATCH home=" << home_id << " away=" << away_id
           << " hg=" << home_goals << " ag=" << away_goals
           << " result=" << result << " budget_home=" << home->budget
           << " budget_away=" << away->budget;
    return output.str();
}

}  // namespace engine
