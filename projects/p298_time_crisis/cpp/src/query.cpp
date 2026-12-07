#include "app.hpp"

bool matchFilters(const Enemy &enemy, const std::string &mode,
                  const std::string &etype, int low, int high) {
    if (mode == "ALIVE" && !enemy.alive) {
        return false;
    }
    if (mode == "DEAD" && enemy.alive) {
        return false;
    }
    if (mode == "TYPE" && enemy.etype != etype) {
        return false;
    }
    if (mode == "HP") {
        if (enemy.hp < low || enemy.hp > high) {
            return false;
        }
    }
    return true;
}

std::string formatEnemy(const Enemy &enemy) {
    std::string state = enemy.alive ? "ALIVE" : "DEAD";
    return "E " + enemy.id + " " + enemy.etype + " " + std::to_string(enemy.hp) +
           "/" + std::to_string(enemy.maxHp) + " " + std::to_string(enemy.threat) +
           " " + state;
}

std::string cmdList(App &app, const std::vector<std::string> &args) {
    std::string mode = "ALL";
    std::string etype;
    int low = 0;
    int high = 0;
    if (args.size() == 0) {
        mode = "ALL";
    } else if (args.size() == 1 &&
               (tokenUpper(args[0]) == "ALIVE" || tokenUpper(args[0]) == "DEAD")) {
        mode = tokenUpper(args[0]);
    } else if (args.size() == 2 && tokenUpper(args[0]) == "TYPE") {
        etype = tokenUpper(args[1]);
        if (findType(etype) == nullptr) {
            return "ERR ARG_TYPE";
        }
        mode = "TYPE";
    } else if (args.size() == 3 && tokenUpper(args[0]) == "HP") {
        long long parsed = 0;
        if (!parseInteger(args[1], parsed)) {
            return "ERR ARG_TYPE";
        }
        low = static_cast<int>(parsed);
        if (!parseInteger(args[2], parsed)) {
            return "ERR ARG_TYPE";
        }
        high = static_cast<int>(parsed);
        if (low < 0 || high > 9999 || low > high) {
            return "ERR ARG_RANGE";
        }
        mode = "HP";
    } else {
        return "ERR ARG_COUNT";
    }
    std::vector<std::string> rows;
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (matchFilters(app.enemies[i], mode, etype, low, high)) {
            rows.push_back(formatEnemy(app.enemies[i]));
        }
    }
    std::string out = "OK LIST count=" + std::to_string(rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        out += "\n" + rows[i];
    }
    return out;
}

std::string cmdQuery(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    if (!validId(args[0])) {
        return "ERR BAD_ID";
    }
    Enemy *enemy = findEnemy(app, args[0]);
    if (enemy == nullptr) {
        return "ERR NO_TARGET";
    }
    std::string label = enemy->alive ? "ALIVE" : "DEAD";
    return "OK QUERY id=" + enemy->id + " type=" + enemy->etype + " hp=" +
           std::to_string(enemy->hp) + " max=" + std::to_string(enemy->maxHp) +
           " threat=" + std::to_string(enemy->threat) + " state=" + label +
           " spawned=" + std::to_string(enemy->spawned);
}
