#include "app.hpp"

using namespace std;

Stats summarize(const State &state) {
    Stats stats;
    stats.rolls = static_cast<int>(state.rolls.size());
    stats.diceCount = 0;
    stats.total = 0;
    for (size_t i = 0; i < state.rolls.size(); i += 1) {
        stats.diceCount += static_cast<int>(state.rolls[i].faces.size());
        stats.total += state.rolls[i].total;
    }
    stats.mean = 0;
    if (stats.diceCount > 0) {
        stats.mean = stats.total / stats.diceCount;
    }
    vector<long long> totals;
    for (size_t i = 0; i < state.rolls.size(); i += 1) {
        totals.push_back(state.rolls[i].total);
    }
    sort(totals.begin(), totals.end());
    stats.median = 0;
    if (!totals.empty()) {
        size_t index = (totals.size() - 1) / 2;
        stats.median = totals[index];
    }
    stats.best = 0;
    stats.worst = 0;
    if (!totals.empty()) {
        stats.best = totals.back();
        stats.worst = totals.front();
    }
    return stats;
}

string distribution(const State &state) {
    int counts[MAX_SIDES + 1];
    for (int i = 0; i <= MAX_SIDES; i += 1) {
        counts[i] = 0;
    }
    for (size_t i = 0; i < state.rolls.size(); i += 1) {
        const Roll &roll = state.rolls[i];
        for (size_t j = 0; j < roll.faces.size(); j += 1) {
            int face = roll.faces[j];
            if (face >= 1 && face <= MAX_SIDES) {
                counts[face] += 1;
            }
        }
    }
    string parts;
    for (int face = 1; face <= state.sides; face += 1) {
        if (counts[face] > 0) {
            if (!parts.empty()) {
                parts += " ";
            }
            parts += to_string(face) + ":" + to_string(counts[face]);
        }
    }
    return "DIST " + parts;
}

vector<string> cmdStats(const State &state) {
    Stats stats = summarize(state);
    string line = "STATS rolls=" + to_string(stats.rolls) + " dice=" + to_string(stats.diceCount);
    line += " total=" + to_string(stats.total) + " mean=" + to_string(stats.mean);
    line += " median=" + to_string(stats.median) + " best=" + to_string(stats.best);
    line += " worst=" + to_string(stats.worst);
    vector<string> lines;
    lines.push_back(line);
    lines.push_back(distribution(state));
    return lines;
}

vector<string> cmdState(const State &state) {
    string line = "STATE sides=" + to_string(state.sides) + " dice=" + to_string(state.dice);
    line += " levels=" + to_string(state.levels) + " seed=" + to_string(state.seed);
    line += " rolls=" + to_string(state.rolls.size()) + " next=" + to_string(state.nextId);
    line += " hist=" + to_string(state.history.size());
    return vector<string>{line};
}
