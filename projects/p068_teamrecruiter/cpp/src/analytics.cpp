#include "app.hpp"

using namespace std;

Stats computeStats(const State &state) {
    Stats stats;
    stats.budget = state.budget;
    long long totalPlayers = static_cast<long long>(state.players.size());
    long long totalSkill = 0;
    long long totalPotential = 0;
    for (const Player &player : state.players) {
        totalSkill += player.skill;
        totalPotential += player.potential;
    }
    if (totalPlayers > 0) {
        stats.avgSkill = totalSkill / totalPlayers;
        stats.avgPotential = totalPotential / totalPlayers;
    }
    vector<Player> available = unsignedPlayers(state);
    vector<Player> signedList = signedPlayers(state);
    stats.available = static_cast<long long>(available.size());
    stats.signedCount = static_cast<long long>(signedList.size());
    for (const Player &player : signedList) {
        stats.signedCost += player.cost;
    }
    map<string, long long> totals = roleTotals(state);
    stats.topRole = "-";
    bool hasBest = false;
    long long bestValue = 0;
    for (const auto &entry : totals) {
        if (!hasBest || entry.second > bestValue) {
            hasBest = true;
            bestValue = entry.second;
            stats.topRole = entry.first;
        } else if (entry.second == bestValue && entry.first < stats.topRole) {
            stats.topRole = entry.first;
        }
    }
    return stats;
}

string formatStats(const Stats &stats) {
    return "STATS " + to_string(stats.available) + " " +
           to_string(stats.signedCount) + " " + to_string(stats.budget) + " " +
           to_string(stats.avgSkill) + " " + to_string(stats.avgPotential) +
           " " + to_string(stats.signedCost) + " " + stats.topRole;
}

vector<string> handleStats(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (parts.size() != 1) {
        return failure("BAD_ARGS");
    }
    Stats stats = computeStats(state);
    return {formatStats(stats)};
}
