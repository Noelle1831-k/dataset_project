#include "common.hpp"

namespace engine {

using namespace std;

Stats computeStats(const vector<Player> &players) {
    Stats stats;
    stats.count = static_cast<i64>(players.size());
    if (players.empty()) {
        return stats;
    }
    vector<i64> values;
    values.reserve(players.size());
    i64 total = 0;
    for (const Player &player : players) {
        values.push_back(player.bestScore);
        total += player.bestScore;
    }
    sort(values.begin(), values.end());
    const i64 count = stats.count;
    stats.avg = total / count;
    stats.median = values[static_cast<size_t>((count - 1) / 2)];
    stats.p90 = values[static_cast<size_t>((9 * count - 1) / 10)];
    const i64 threshold = stats.avg > 0 ? stats.avg * 2 : 0;
    for (const i64 value : values) {
        if (value > threshold) {
            stats.outliers += 1;
        }
    }
    return stats;
}

string renderFilter(const vector<Player> &players) {
    const Stats stats = computeStats(players);
    ostringstream output;
    output << "COUNT " << stats.count << "\n";
    output << "AVG " << stats.avg << "\n";
    output << "MEDIAN " << stats.median << "\n";
    output << "P90 " << stats.p90 << "\n";
    output << "OUTLIERS " << stats.outliers;
    for (const Player &player : players) {
        output << "\nROW name=" << player.name << " theme=" << player.theme
               << " difficulty=" << player.difficulty
               << " best=" << player.bestScore << " games=" << player.games;
    }
    return output.str();
}

string renderLeaderboard(const vector<Player> &players) {
    ostringstream output;
    output << "TOP " << players.size();
    i64 rank = 1;
    for (const Player &player : players) {
        output << "\nRANK " << rank << " name=" << player.name
               << " score=" << player.bestScore << " games=" << player.games;
        rank += 1;
    }
    return output.str();
}

} // namespace engine
