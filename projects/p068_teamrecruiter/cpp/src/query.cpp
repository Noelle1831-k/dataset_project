#include "app.hpp"

using namespace std;

bool matchesQuery(const Player &player, const string &role,
                  long long minimumSkill, long long maximumCost) {
    if (player.signedFlag) {
        return false;
    }
    if (role != "*" && player.role != role) {
        return false;
    }
    if (player.skill < minimumSkill) {
        return false;
    }
    if (player.cost > maximumCost) {
        return false;
    }
    return true;
}

vector<string> handleQuery(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (!hasArity(parts, 4)) {
        return failure("BAD_ARGS");
    }
    const string role = parts[1];
    long long minimumSkill = 0;
    long long maximumCost = 0;
    if (!tokenOk(role)) {
        return failure("BAD_ARGS");
    }
    if (!parseNonNeg(parts[2], minimumSkill) || !parseNonNeg(parts[3], maximumCost)) {
        return failure("BAD_NUM");
    }
    vector<Player> matches;
    for (const Player &player : state.players) {
        if (matchesQuery(player, role, minimumSkill, maximumCost)) {
            matches.push_back(player);
        }
    }
    sort(matches.begin(), matches.end(), [](const Player &left, const Player &right) {
        return left.id < right.id;
    });
    vector<string> lines;
    lines.push_back("COUNT " + to_string(matches.size()));
    for (const Player &player : matches) {
        lines.push_back("PLAYER " + player.id + " " + to_string(player.skill) +
                        " " + to_string(player.potential) + " " +
                        to_string(player.cost));
    }
    return lines;
}
