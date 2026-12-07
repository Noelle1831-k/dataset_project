#include "app.hpp"

#include <algorithm>
#include <string>

namespace analytics {

int integerAverage(int total, int count) {
    if (count == 0) {
        return 0;
    }
    if (total >= 0) {
        return total / count;
    }
    return -((-total) / count);
}

Stats computeStats(const GameState &state) {
    Stats stats;
    std::vector<int> scores;
    std::vector<Player> ordered = ranking::sortPlayers(state.playerList());
    for (const Player &player : state.players) {
        scores.push_back(player.score);
    }
    std::sort(scores.begin(), scores.end());
    int total = 0;
    for (int score : scores) {
        total += score;
    }
    stats.count = static_cast<int>(scores.size());
    stats.target = state.target;
    stats.leader = 0;
    stats.best = 0;
    if (!ordered.empty()) {
        stats.leader = ordered[0].pid;
        stats.best = ordered[0].score;
    }
    stats.sum = total;
    stats.avg = integerAverage(total, stats.count);
    stats.median = 0;
    if (stats.count > 0) {
        stats.median = scores[(stats.count - 1) / 2];
    }
    stats.energy = 0;
    stats.completed = 0;
    for (const Player &player : state.players) {
        stats.energy += player.energy;
        if (player.score >= state.target) {
            stats.completed += 1;
        }
    }
    return stats;
}

std::string formatStats(const Stats &stats) {
    return "STATS " + std::to_string(stats.count) + " " +
           std::to_string(stats.target) + " " + std::to_string(stats.leader) +
           " " + std::to_string(stats.best) + " " + std::to_string(stats.sum) +
           " " + std::to_string(stats.avg) + " " +
           std::to_string(stats.median) + " " +
           std::to_string(stats.energy) + " " +
           std::to_string(stats.completed);
}

}  // namespace analytics
