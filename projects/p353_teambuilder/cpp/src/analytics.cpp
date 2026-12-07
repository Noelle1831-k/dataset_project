#include "app.hpp"

#include <algorithm>

using namespace std;

Summary matchSummary(const State &state) {
    Summary summary;
    summary.wins = 0;
    summary.draws = 0;
    summary.losses = 0;
    summary.points = 0;
    for (size_t index = 0; index < state.matches.size(); index += 1) {
        const MatchEntry &entry = state.matches[index];
        if (entry.result == "WIN") {
            summary.wins += 1;
        } else if (entry.result == "DRAW") {
            summary.draws += 1;
        } else {
            summary.losses += 1;
        }
        summary.points += entry.points;
    }
    return summary;
}

int medianSkill(const State &state) {
    vector<int> values;
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        values.push_back(state.roster[index].skill);
    }
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t size = values.size();
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int peakSkill(const State &state) {
    if (state.roster.empty()) {
        return 0;
    }
    int best = state.roster[0].skill;
    for (size_t index = 1; index < state.roster.size(); index += 1) {
        if (state.roster[index].skill > best) {
            best = state.roster[index].skill;
        }
    }
    return best;
}

string statsLine(const State &state) {
    int count = rosterCount(state);
    int mean = 0;
    if (count > 0) {
        mean = totalSkill(state) / count;
    }
    Summary summary = matchSummary(state);
    return "STATS budget=" + to_string(state.budget) + " tick=" +
           to_string(state.tick) + " roster=" + to_string(count) +
           " wins=" + to_string(summary.wins) + " draws=" +
           to_string(summary.draws) + " losses=" + to_string(summary.losses) +
           " points=" + to_string(summary.points) + " mean_skill=" +
           to_string(mean) + " median_skill=" + to_string(medianSkill(state)) +
           " top_skill=" + to_string(peakSkill(state)) +
           " spent=" + to_string(totalSpent(state));
}
