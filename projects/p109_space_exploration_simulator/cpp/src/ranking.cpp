#include "app.hpp"

vector<Ship> rankShips(const Game &game, const vector<Ship> &ships) {
    vector<Ship> ordered = ships;
    sort(ordered.begin(), ordered.end(), [&game](const Ship &left, const Ship &right) {
        int leftPower = shipPower(game, left);
        int rightPower = shipPower(game, right);
        if (leftPower != rightPower) {
            return leftPower > rightPower;
        }
        return left.id < right.id;
    });
    return ordered;
}

vector<Ship> topShips(const Game &game, const vector<Ship> &ships, int limit) {
    vector<Ship> ordered = rankShips(game, ships);
    if (limit >= static_cast<int>(ordered.size())) {
        return ordered;
    }
    vector<Ship> sliced;
    for (int i = 0; i < limit; ++i) {
        sliced.push_back(ordered[static_cast<size_t>(i)]);
    }
    return sliced;
}

vector<Colony> rankColonies(const vector<Colony> &colonies) {
    vector<Colony> ordered = colonies;
    sort(ordered.begin(), ordered.end(), [](const Colony &left, const Colony &right) {
        long long leftIncome = colonyIncome(left);
        long long rightIncome = colonyIncome(right);
        if (leftIncome != rightIncome) {
            return leftIncome > rightIncome;
        }
        return left.pid < right.pid;
    });
    return ordered;
}
