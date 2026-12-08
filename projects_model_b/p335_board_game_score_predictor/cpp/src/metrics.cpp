#include "common.hpp"

using namespace std;
using namespace engine;

ScoreStats engine::score_statistics(const vector<i64> &values) {
    ScoreStats stats;
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 score : ordered) {
        total += score;
    }
    stats.count = static_cast<i64>(ordered.size());
    stats.mean = total / stats.count;
    i64 middle = stats.count / 2;
    if (stats.count % 2 == 1) {
        stats.median = ordered[static_cast<size_t>(middle)];
    } else {
        stats.median = (ordered[static_cast<size_t>(middle - 1)] +
                        ordered[static_cast<size_t>(middle)]) / 2;
    }
    i64 p90_index = (9 * stats.count + 9) / 10 - 1;
    stats.p90 = ordered[static_cast<size_t>(p90_index)];
    for (i64 score : ordered) {
        if (score > stats.mean + 250) {
            stats.outliers += 1;
        }
    }
    stats.min = ordered.front();
    stats.max = ordered.back();
    return stats;
}

string engine::format_stats(const string &game_code, i64 player_count,
                            const vector<i64> &values) {
    ScoreStats stats = score_statistics(values);
    return "STATS " + game_code + " players=" + to_string(player_count) +
           " matches=" + to_string(stats.count) +
           " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) +
           " p90=" + to_string(stats.p90) +
           " min=" + to_string(stats.min) +
           " max=" + to_string(stats.max) +
           " outliers=" + to_string(stats.outliers);
}

string engine::format_inspect(const Player &player) {
    i64 average = player.average();
    return "INSPECT " + player.player_id +
           " game=" + player.game_code +
           " skill=" + to_string(player.skill_bp) +
           " strategy=" + strategy_name(player.strategy) +
           " matches=" + to_string(player.matches) +
           " avg=" + to_string(average) +
           " best=" + to_string(player.best) +
           " predict=" + to_string(projection(player, 4));
}

string engine::format_rollback(i64 requested, i64 remaining) {
    return "OK ROLLBACK " + to_string(requested) +
           " actions=" + to_string(remaining);
}
