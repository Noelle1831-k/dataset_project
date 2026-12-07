#include "app.hpp"

long long threatOf(const Enemy &enemy) {
    return enemy.hp * enemy.atk;
}

bool rankBefore(const Enemy &left, const Enemy &right) {
    long long leftThreat = threatOf(left);
    long long rightThreat = threatOf(right);
    if (leftThreat != rightThreat) {
        return leftThreat > rightThreat;
    }
    if (left.hp != right.hp) {
        return left.hp > right.hp;
    }
    return left.eid < right.eid;
}

Outcome topEnemies(const Game &game, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return failure("ARG");
    }
    long long k = 0;
    if (!parseInteger(args[0], k)) {
        return failure("ARG");
    }
    if (!inRange(k, 1, 200)) {
        return failure("RANGE");
    }
    std::vector<Enemy> pool = game.enemies;
    std::sort(pool.begin(), pool.end(), rankBefore);
    size_t wanted = static_cast<size_t>(k);
    if (wanted > pool.size()) {
        wanted = pool.size();
    }
    std::vector<std::string> rows;
    std::ostringstream header;
    header << "OK TOP k=" << k << " n=" << wanted;
    rows.push_back(header.str());
    int position = 1;
    for (size_t i = 0; i < wanted; ++i) {
        std::ostringstream line;
        line << "R " << position << " id=" << pool[i].eid
             << " threat=" << threatOf(pool[i]) << " hp=" << pool[i].hp
             << " atk=" << pool[i].atk;
        rows.push_back(line.str());
        position += 1;
    }
    return success(rows);
}
