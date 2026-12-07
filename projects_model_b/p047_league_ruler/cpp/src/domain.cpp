#include "common.hpp"

namespace engine {

i64 Team::goal_diff() const {
    return goals_for - goals_against;
}

std::string outcome(i64 home_goals, i64 away_goals) {
    if (home_goals > away_goals) {
        return "HOME";
    }
    if (away_goals > home_goals) {
        return "AWAY";
    }
    return "DRAW";
}

std::pair<i64, i64> match_income(i64 home_goals, i64 away_goals,
                                 const std::string &result) {
    const i64 total = home_goals + away_goals;
    const i64 home_prize =
        result == "HOME" ? 2000 : (result == "DRAW" ? 1000 : 0);
    const i64 away_prize =
        result == "AWAY" ? 2000 : (result == "DRAW" ? 1000 : 0);
    return {500 + total * 100 + home_prize, 300 + total * 50 + away_prize};
}

void record_score(Team &team, i64 goals_for, i64 goals_against) {
    team.played += 1;
    team.goals_for += goals_for;
    team.goals_against += goals_against;
    if (goals_for > goals_against) {
        team.wins += 1;
        team.points += WIN_POINTS;
    } else if (goals_for == goals_against) {
        team.draws += 1;
        team.points += DRAW_POINTS;
    } else {
        team.losses += 1;
    }
}

void apply_contract(Team &team, const Contract &contract) {
    team.budget -= contract.salary;
    team.payroll += contract.salary;
    team.players += 1;
    team.rating = std::min(MAX_RATING, team.rating + contract.impact);
}

bool rank_less(const Team &left, const Team &right) {
    if (left.points != right.points) {
        return left.points > right.points;
    }
    if (left.goal_diff() != right.goal_diff()) {
        return left.goal_diff() > right.goal_diff();
    }
    if (left.goals_for != right.goals_for) {
        return left.goals_for > right.goals_for;
    }
    return left.team_id < right.team_id;
}

}  // namespace engine
