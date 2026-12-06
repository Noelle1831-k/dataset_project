#include "app.hpp"

using namespace std;

vector<const Target *> activeTargets(const GameState &state) {
    vector<const Target *> active;
    for (size_t i = 0; i < state.targets.size(); i += 1) {
        if (state.targets[i].status == 0) {
            active.push_back(&state.targets[i]);
        }
    }
    return active;
}

string statsLine(const GameState &state) {
    vector<const Target *> active = activeTargets(state);
    int down = static_cast<int>(state.targets.size()) - static_cast<int>(active.size());
    int totalValue = 0;
    int totalDifficulty = 0;
    for (size_t i = 0; i < active.size(); i += 1) {
        totalValue += active[i]->value;
        totalDifficulty += active[i]->difficulty;
    }
    int meanDifficulty = 0;
    if (!active.empty()) {
        meanDifficulty = totalDifficulty / static_cast<int>(active.size());
    }
    return "S targets=" + to_string(state.targets.size()) +
           " active=" + to_string(active.size()) +
           " down=" + to_string(down) +
           " value=" + to_string(totalValue) +
           " score=" + to_string(state.score) +
           " alert=" + to_string(state.alert) +
           " avgdiff=" + to_string(meanDifficulty) +
           " turns=" + to_string(state.turn) +
           " combo=" + to_string(state.combo);
}
