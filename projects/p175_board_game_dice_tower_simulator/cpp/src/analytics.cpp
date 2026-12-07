#include "app.hpp"

namespace app {

long long meanScore(long long total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / static_cast<long long>(count);
}

long long medianScore(const std::vector<Player> &players) {
    if (players.empty()) {
        return 0;
    }
    std::vector<Player> scored = filterByScore(players, 0);
    std::vector<long long> values;
    for (size_t i = 0; i < scored.size(); i += 1) {
        values.push_back(scored[i].score);
    }
    std::sort(values.begin(), values.end());
    size_t size = values.size();
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

void scoreExtremes(const std::vector<Player> &players, long long &high, long long &low) {
    high = 0;
    low = 0;
    if (players.empty()) {
        return;
    }
    const Player *best = NULL;
    for (size_t i = 0; i < players.size(); i += 1) {
        best = upsertBest(best, players[i]);
    }
    std::vector<Player> ordered = rankPlayers(players);
    high = best->score;
    low = ordered[ordered.size() - 1].score;
}

Stats buildStats(const Game &game) {
    Stats stats;
    stats.count = static_cast<int>(game.players.size());
    stats.rolls = static_cast<int>(game.rolls.size());
    stats.total = totalScore(game.players);
    scoreExtremes(game.players, stats.high, stats.low);
    stats.mean = meanScore(stats.total, stats.count);
    stats.median = medianScore(game.players);
    return stats;
}

std::string statsLine(const Game &game) {
    Stats stats = buildStats(game);
    return "OK STATS " + std::to_string(stats.count) + " " + std::to_string(stats.rolls) +
           " " + std::to_string(stats.total) + " " + std::to_string(stats.high) + " " +
           std::to_string(stats.low) + " " + std::to_string(stats.mean) + " " +
           std::to_string(stats.median);
}

}  // namespace app
