#include "app.hpp"

using namespace std;

int targetPriority(const Target &target) {
    return (target.value * 1000) / (target.difficulty + 10);
}

vector<const Target *> rankedActive(const GameState &state) {
    vector<const Target *> active;
    for (size_t i = 0; i < state.targets.size(); i += 1) {
        if (state.targets[i].status == 0) {
            active.push_back(&state.targets[i]);
        }
    }
    sort(active.begin(), active.end(), [](const Target *left, const Target *right) {
        int leftPriority = targetPriority(*left);
        int rightPriority = targetPriority(*right);
        if (leftPriority != rightPriority) {
            return leftPriority > rightPriority;
        }
        if (left->value != right->value) {
            return left->value > right->value;
        }
        return left->id < right->id;
    });
    return active;
}

string runRank(const GameState &state, int limit) {
    vector<const Target *> active = rankedActive(state);
    if (active.empty()) {
        return "NONE";
    }
    int selected = min(limit, static_cast<int>(active.size()));
    string output;
    for (int i = 0; i < selected; i += 1) {
        if (i > 0) {
            output += "\n";
        }
        const Target *target = active[static_cast<size_t>(i)];
        output += "R " + to_string(i + 1) + " " + target->id + " " +
                  to_string(targetPriority(*target));
    }
    return output;
}
