#include "common.hpp"

#include <algorithm>

using namespace std;
using namespace engine;

namespace {
i64 percentile(const vector<i64>& values, int pct) {
    if (values.empty()) {
        return 0;
    }
    size_t index = static_cast<size_t>((pct * (static_cast<int>(values.size()) - 1)) / 100);
    return values[index];
}
}  // namespace

Metrics::Metrics(Registry& target) : registry(target) {}

MetricsData Metrics::compute() const {
    MetricsData data;
    vector<Player*> players = registry.allPlayers();
    vector<i64> scores;
    scores.reserve(players.size());
    for (const Player* player : players) {
        scores.push_back(player->score);
        data.total_score += player->score;
        if (player->status == ALIVE) {
            data.alive += 1;
        }
        if (player->status == DOWN) {
            data.down += 1;
        }
        if (player->team == "red") {
            data.red += 1;
        }
        if (player->team == "blue") {
            data.blue += 1;
        }
    }
    sort(scores.begin(), scores.end());
    data.players = static_cast<i64>(players.size());
    data.avg_score = data.players == 0 ? 0 : data.total_score / data.players;
    data.median = percentile(scores, 50);
    data.p25 = percentile(scores, 25);
    data.p75 = percentile(scores, 75);
    data.max_score = scores.empty() ? 0 : scores.back();
    data.min_score = scores.empty() ? 0 : scores.front();
    if (data.avg_score > 0) {
        for (i64 score : scores) {
            if (score > data.avg_score * 2) {
                data.outliers += 1;
            }
        }
    }
    return data;
}

string Metrics::report(i64 tick) const {
    MetricsData data = compute();
    ostringstream out;
    out << "REPORT players=" << data.players << " alive=" << data.alive
        << " down=" << data.down << " red=" << data.red << " blue=" << data.blue
        << " tick=" << tick << " total_score=" << data.total_score
        << " avg_score=" << data.avg_score << " median=" << data.median
        << " p25=" << data.p25 << " p75=" << data.p75 << " max=" << data.max_score
        << " min=" << data.min_score << " outliers=" << data.outliers;
    return out.str();
}
