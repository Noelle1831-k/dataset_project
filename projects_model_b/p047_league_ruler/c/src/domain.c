#include "common.h"

int64_t dom_goal_diff(const Team *team) {
    return team->goals_for - team->goals_against;
}

const char *dom_outcome(int64_t home_goals, int64_t away_goals) {
    if (home_goals > away_goals) {
        return "HOME";
    }
    if (away_goals > home_goals) {
        return "AWAY";
    }
    return "DRAW";
}

void dom_match_income(int64_t home_goals, int64_t away_goals,
                      const char *result, int64_t *home_income,
                      int64_t *away_income) {
    int64_t total = home_goals + away_goals;
    int64_t home_prize = 0;
    int64_t away_prize = 0;
    if (strcmp(result, "HOME") == 0) {
        home_prize = 2000;
    } else if (strcmp(result, "DRAW") == 0) {
        home_prize = 1000;
        away_prize = 1000;
    } else if (strcmp(result, "AWAY") == 0) {
        away_prize = 2000;
    }
    *home_income = 500 + total * 100 + home_prize;
    *away_income = 300 + total * 50 + away_prize;
}

void dom_record_score(Team *team, int64_t goals_for, int64_t goals_against) {
    team->played++;
    team->goals_for += goals_for;
    team->goals_against += goals_against;
    if (goals_for > goals_against) {
        team->wins++;
        team->points += WIN_POINTS;
    } else if (goals_for == goals_against) {
        team->draws++;
        team->points += DRAW_POINTS;
    } else {
        team->losses++;
    }
}

void dom_apply_contract(Team *team, const Contract *contract) {
    team->budget -= contract->salary;
    team->payroll += contract->salary;
    team->players++;
    if (team->rating + contract->impact > MAX_RATING) {
        team->rating = MAX_RATING;
    } else {
        team->rating += contract->impact;
    }
}

bool dom_rank_less(const Team *left, const Team *right) {
    if (left->points != right->points) {
        return left->points > right->points;
    }
    if (dom_goal_diff(left) != dom_goal_diff(right)) {
        return dom_goal_diff(left) > dom_goal_diff(right);
    }
    if (left->goals_for != right->goals_for) {
        return left->goals_for > right->goals_for;
    }
    return strcmp(left->team_id, right->team_id) < 0;
}
