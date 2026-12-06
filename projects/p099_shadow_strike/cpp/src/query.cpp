#include "app.hpp"

using namespace std;

vector<const Target *> selectTargets(const GameState &state, const string &zone,
                                     const string &status, int minValue) {
    vector<const Target *> matches;
    for (size_t i = 0; i < state.targets.size(); i += 1) {
        const Target &target = state.targets[i];
        if (zone != "-" && target.zone != zone) {
            continue;
        }
        if (status == "active" && target.status != 0) {
            continue;
        }
        if (status == "down" && target.status != 1) {
            continue;
        }
        if (target.value < minValue) {
            continue;
        }
        matches.push_back(&target);
    }
    sort(matches.begin(), matches.end(), [](const Target *left, const Target *right) {
        return left->id < right->id;
    });
    return matches;
}

string runQuery(const GameState &state, const string &zone,
                const string &status, int minValue) {
    vector<const Target *> matches = selectTargets(state, zone, status, minValue);
    if (matches.empty()) {
        return "NONE";
    }
    string output;
    for (size_t i = 0; i < matches.size(); i += 1) {
        if (i > 0) {
            output += "\n";
        }
        const Target *target = matches[i];
        output += "T " + target->id + " " + target->zone + " " +
                  to_string(target->difficulty) + " " + to_string(target->value) + " " +
                  statusName(*target) + " " + to_string(target->attempts);
    }
    return output;
}
