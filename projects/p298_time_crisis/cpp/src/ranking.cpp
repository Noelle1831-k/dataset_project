#include "app.hpp"

bool rankCompare(const Enemy &a, const Enemy &b) {
    if (a.threat != b.threat) {
        return a.threat > b.threat;
    }
    if (a.hp != b.hp) {
        return a.hp < b.hp;
    }
    return a.id < b.id;
}

std::vector<Enemy> orderLive(const App &app) {
    std::vector<Enemy> live;
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (app.enemies[i].alive) {
            live.push_back(app.enemies[i]);
        }
    }
    std::sort(live.begin(), live.end(), rankCompare);
    return live;
}

std::string cmdRank(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG_COUNT";
    }
    int k = 0;
    if (!parseRange(args[0], 1, MAX_ENEMIES, k)) {
        return "ERR ARG_RANGE";
    }
    std::vector<Enemy> ordered = orderLive(app);
    int limit = k;
    if (limit > static_cast<int>(ordered.size())) {
        limit = static_cast<int>(ordered.size());
    }
    std::string out = "OK RANK count=" + std::to_string(limit);
    int pos = 0;
    while (pos < limit) {
        const Enemy &enemy = ordered[pos];
        out += "\nR " + std::to_string(pos + 1) + " " + enemy.id + " " +
               enemy.etype + " " + std::to_string(enemy.threat) + " " +
               std::to_string(enemy.hp);
        pos += 1;
    }
    return out;
}
