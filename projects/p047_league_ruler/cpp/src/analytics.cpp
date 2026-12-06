#include "app.hpp"

#include <array>

using namespace std;

vector<string> build_stats(const State& state) {
    vector<string> lines;
    lines.push_back(
        "STATS teams=" + to_string(state.teams.size()) +
        " players=" + to_string(state.players.size()) +
        " budget=" + to_string(state.budget) +
        " wage_bill=" + to_string(state.wage_bill) +
        " cap=" + to_string(state.wage_cap) +
        " matches=" + to_string(state.matches) +
        " goals=" + to_string(state.goals) +
        " revenue=" + to_string(state.revenue));
    const Team* top = leader(state);
    if (top == nullptr) {
        lines.push_back("LEADER team=0 name=NONE points=0 gd=0");
    } else {
        lines.push_back(
            "LEADER team=" + to_string(top->team_id) +
            " name=" + top->name +
            " points=" + to_string(top->points) +
            " gd=" + to_string(top->goal_diff()));
    }
    const array<string, 4> roles = {"GK", "DEF", "MID", "FWD"};
    for (const string& role : roles) {
        int count = 0;
        long long total = 0;
        for (const auto& entry : state.players) {
            if (entry.second.role == role) {
                count += 1;
                total += entry.second.rating;
            }
        }
        long long average = count > 0 ? total / count : 0;
        lines.push_back("ROLE " + role + " count=" + to_string(count) +
                        " avg=" + to_string(average));
    }
    return lines;
}
