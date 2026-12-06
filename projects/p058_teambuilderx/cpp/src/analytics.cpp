#include "app.hpp"

long long total_payroll(const std::vector<Player *> &roster) {
    long long payroll = 0;
    for (std::size_t index = 0; index < roster.size(); ++index) {
        payroll += roster[index]->salary;
    }
    return payroll;
}

std::vector<int> rating_list(const std::vector<Player *> &roster) {
    std::vector<int> values;
    for (std::size_t index = 0; index < roster.size(); ++index) {
        values.push_back(roster[index]->rating);
    }
    return values;
}

int average_rating(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t index = 0; index < values.size(); ++index) {
        total += values[index];
    }
    return static_cast<int>(total / static_cast<long long>(values.size()));
}

int median_rating(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int maximum_rating(const std::vector<int> &values) {
    int best = 0;
    for (std::size_t index = 0; index < values.size(); ++index) {
        if (values[index] > best) {
            best = values[index];
        }
    }
    return best;
}

int win_percent_bp(const Team &team) {
    int matches = team.wins + team.draws + team.losses;
    if (matches == 0) {
        return 0;
    }
    return team.wins * 10000 / matches;
}

TeamStats team_stats(State &state, const Team &team) {
    std::vector<Player *> roster = active_roster(state, team);
    std::vector<int> ratings = rating_list(roster);
    TeamStats stats;
    stats.players = static_cast<int>(roster.size());
    stats.payroll = total_payroll(roster);
    stats.average = average_rating(ratings);
    stats.median = median_rating(ratings);
    stats.maximum = maximum_rating(ratings);
    stats.goals_for = team.gf;
    stats.goals_against = team.ga;
    stats.win_bp = win_percent_bp(team);
    stats.power = team_power(state, team);
    stats.points = team_points(team);
    return stats;
}
