#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {

bool known_metric(const string& metric) {
    static const char* names[] = {
        "points", "goals", "assists", "shots", "matches", "poss_avg", "acc_bp"
    };
    for (const char* name : names) {
        if (metric == name) {
            return true;
        }
    }
    return false;
}

}  // namespace

namespace engine {

Team make_team(const string& name, const string& league) {
    Team team;
    team.name = name;
    team.league = league;
    return team;
}

bool valid_result(const string& result) {
    return result == "W" || result == "D" || result == "L";
}

void apply_match(Team& team, i64 goals, i64 assists, i64 shots, i64 possession,
                 const string& result, string& old_last) {
    old_last = team.last;
    team.matches += 1;
    team.goals += goals;
    team.assists += assists;
    team.shots += shots;
    team.possession_sum += possession;
    if (result == "W") {
        team.wins += 1;
        team.points += 3;
    } else if (result == "D") {
        team.draws += 1;
        team.points += 1;
    } else {
        team.losses += 1;
    }
    team.last = result;
    team.history.push_back(result);
}

void undo_match(Team& team, i64 goals, i64 assists, i64 shots, i64 possession,
                const string& result, const string& old_last) {
    team.matches -= 1;
    team.goals -= goals;
    team.assists -= assists;
    team.shots -= shots;
    team.possession_sum -= possession;
    if (result == "W") {
        team.wins -= 1;
        team.points -= 3;
    } else if (result == "D") {
        team.draws -= 1;
        team.points -= 1;
    } else {
        team.losses -= 1;
    }
    if (!team.history.empty()) {
        team.history.pop_back();
    }
    team.last = old_last;
}

bool valid_metric(const string& metric) {
    return known_metric(metric);
}

bool metric_value(const Team& team, const string& metric, i64& value) {
    if (metric == "points") {
        value = team.points;
    } else if (metric == "goals") {
        value = team.goals;
    } else if (metric == "assists") {
        value = team.assists;
    } else if (metric == "shots") {
        value = team.shots;
    } else if (metric == "matches") {
        value = team.matches;
    } else if (metric == "poss_avg") {
        value = team.matches == 0 ? 0 : team.possession_sum / team.matches;
    } else if (metric == "acc_bp") {
        value = team.shots == 0 ? 0 : team.goals * 10000 / team.shots;
    } else {
        return false;
    }
    return true;
}

}  // namespace engine
