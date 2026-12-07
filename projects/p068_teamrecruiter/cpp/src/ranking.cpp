#include "app.hpp"

using namespace std;

long long scoreOf(const Player &player) {
    return player.skill * 3 + player.potential * 2 - player.cost;
}

vector<Player> rankPlayers(vector<Player> players, long long limit) {
    sort(players.begin(), players.end(), [](const Player &left, const Player &right) {
        long long leftValue = scoreOf(left);
        long long rightValue = scoreOf(right);
        if (leftValue != rightValue) {
            return leftValue > rightValue;
        }
        if (left.skill != right.skill) {
            return left.skill > right.skill;
        }
        if (left.potential != right.potential) {
            return left.potential > right.potential;
        }
        return left.id < right.id;
    });
    long long wanted = limit;
    if (wanted < static_cast<long long>(players.size())) {
        players.resize(static_cast<size_t>(wanted));
    }
    return players;
}

vector<string> handleRank(State &state, const vector<string> &parts) {
    if (!state.initialized) {
        return failure("NO_INIT");
    }
    if (!hasArity(parts, 2)) {
        return failure("BAD_ARGS");
    }
    long long limit = 0;
    if (!parsePositive(parts[1], limit)) {
        return failure("BAD_NUM");
    }
    vector<Player> ranked = rankPlayers(unsignedPlayers(state), limit);
    vector<string> lines;
    lines.push_back("RANK " + to_string(ranked.size()));
    int position = 1;
    for (const Player &player : ranked) {
        lines.push_back("RANK " + to_string(position) + " " + player.id + " " +
                        to_string(scoreOf(player)));
        position += 1;
    }
    return lines;
}
