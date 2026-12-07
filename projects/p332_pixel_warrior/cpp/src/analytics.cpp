#include "app.hpp"

long long totalHp(const Game &game) {
    long long total = 0;
    for (size_t i = 0; i < game.enemies.size(); ++i) {
        total = total + game.enemies[i].hp;
    }
    return total;
}

long long totalAtk(const Game &game) {
    long long total = 0;
    for (size_t i = 0; i < game.enemies.size(); ++i) {
        total = total + game.enemies[i].atk;
    }
    return total;
}

long long maxThreat(const Game &game) {
    long long peak = 0;
    for (size_t i = 0; i < game.enemies.size(); ++i) {
        long long value = game.enemies[i].hp * game.enemies[i].atk;
        if (value > peak) {
            peak = value;
        }
    }
    return peak;
}

long long medianHp(const Game &game) {
    std::vector<long long> values;
    for (size_t i = 0; i < game.enemies.size(); ++i) {
        values.push_back(game.enemies[i].hp);
    }
    std::sort(values.begin(), values.end());
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

long long weaponTotal(const Game &game) {
    long long total = 0;
    for (int i = 0; i < 3; ++i) {
        total = total + game.weapons[i];
    }
    return total;
}

Outcome stateLines(const Game &game, int depth) {
    std::ostringstream out;
    out << "OK STATE wave=" << game.wave << " max_waves=" << game.maxWaves
        << " hp=" << game.hp << " atk=" << game.atk
        << " score=" << game.score << " coins=" << game.coins
        << " enemies=" << game.enemies.size() << " mode=" << modeOf(game)
        << " undo=" << depth;
    std::vector<std::string> rows;
    rows.push_back(out.str());
    return success(rows);
}

Outcome statsLines(const Game &game, int depth) {
    long long count = static_cast<long long>(game.enemies.size());
    long long hpTotal = totalHp(game);
    long long atkTotal = totalAtk(game);
    long long mean = 0;
    if (count > 0) {
        mean = hpTotal / count;
    }
    std::ostringstream out;
    out << "OK STATS n=" << count << " total_hp=" << hpTotal
        << " total_atk=" << atkTotal << " mean_hp=" << mean
        << " median_hp=" << medianHp(game)
        << " max_threat=" << maxThreat(game)
        << " score=" << game.score << " coins=" << game.coins
        << " weapons=" << weaponTotal(game) << " undo=" << depth;
    std::vector<std::string> rows;
    rows.push_back(out.str());
    return success(rows);
}
