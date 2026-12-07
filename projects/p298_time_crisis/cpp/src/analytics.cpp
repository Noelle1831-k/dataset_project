#include "app.hpp"

int integerMean(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    return total / static_cast<int>(values.size());
}

int lowerMedian(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    int index = (static_cast<int>(ordered.size()) - 1) / 2;
    return ordered[index];
}

int topThreat(const App &app) {
    int best = 0;
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (app.enemies[i].alive && app.enemies[i].threat > best) {
            best = app.enemies[i].threat;
        }
    }
    return best;
}

int killBasisPoints(const App &app) {
    if (app.shots == 0) {
        return 0;
    }
    return app.kills * 10000 / app.shots;
}

std::string cmdStats(App &app, const std::vector<std::string> &args) {
    if (args.size() != 0) {
        return "ERR ARG_COUNT";
    }
    std::vector<int> values;
    for (std::size_t i = 0; i < app.enemies.size(); ++i) {
        if (app.enemies[i].alive) {
            values.push_back(app.enemies[i].hp);
        }
    }
    return "OK STATS tick=" + std::to_string(app.tick) + " hp=" +
           std::to_string(app.hp) + " max_hp=" + std::to_string(app.maxHp) +
           " ammo=" + std::to_string(app.ammo) + " ammo_cap=" +
           std::to_string(app.ammoCap) + " armor=" + std::to_string(app.armor) +
           " cover=" + std::to_string(app.cover) + " score=" +
           std::to_string(app.score) + " kills=" + std::to_string(app.kills) +
           " shots=" + std::to_string(app.shots) + " kill_bp=" +
           std::to_string(killBasisPoints(app)) + " alive=" +
           std::to_string(aliveCount(app)) + " dead=" +
           std::to_string(deadCount(app)) + " threat=" +
           std::to_string(totalThreat(app)) + " avg_hp=" +
           std::to_string(integerMean(values)) + " med_hp=" +
           std::to_string(lowerMedian(values)) + " top_threat=" +
           std::to_string(topThreat(app)) + " status=" + app.status;
}
