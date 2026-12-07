#include "app.hpp"

long long scoreOf(const Ship &ship) {
    return ship.power * 10 + ship.hull * 3 + static_cast<long long>(ship.upgrades) * 7;
}

bool rankLess(const Ship &a, const Ship &b) {
    long long left = scoreOf(a);
    long long right = scoreOf(b);
    if (left != right) {
        return left > right;
    }
    return a.sid < b.sid;
}

std::vector<Ship> rankShips(Armada &state) {
    std::vector<Ship> ships;
    std::vector<std::string> ids = orderedIds(state);
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        Ship *ship = findShip(state, ids[i]);
        if (ship != nullptr) {
            ships.push_back(*ship);
        }
    }
    for (std::size_t i = 1; i < ships.size(); i += 1) {
        Ship key = ships[i];
        std::size_t j = i;
        while (j > 0 && rankLess(key, ships[j - 1])) {
            ships[j] = ships[j - 1];
            j -= 1;
        }
        ships[j] = key;
    }
    return ships;
}

void cmdRank(Armada &state, const std::vector<std::string> &args, std::vector<std::string> &out) {
    if (args.size() > 1) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long limit = DEFAULT_TOP;
    if (args.size() == 1) {
        if (!parseIntToken(args[0], limit)) {
            out.push_back("ERR ARGS");
            return;
        }
        if (limit <= 0) {
            out.push_back("ERR RANGE");
            return;
        }
    }
    if (limit > MAX_TOP) {
        limit = MAX_TOP;
    }
    std::vector<Ship> ships = rankShips(state);
    if (static_cast<long long>(ships.size()) < limit) {
        limit = static_cast<long long>(ships.size());
    }
    out.push_back("OK RANK n=" + std::to_string(limit));
    for (long long index = 0; index < limit; index += 1) {
        const Ship &ship = ships[static_cast<std::size_t>(index)];
        out.push_back("R " + std::to_string(index + 1) + " " + ship.sid + " " +
                      std::to_string(scoreOf(ship)));
    }
}
