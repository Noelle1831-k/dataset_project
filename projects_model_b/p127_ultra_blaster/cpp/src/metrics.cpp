#include "common.hpp"

using namespace std;
using namespace engine;

MetricsSummary MetricsCalculator::summarize(const vector<Enemy> &enemies) const {
    MetricsSummary metrics;
    vector<i64> hulls;
    vector<i64> threats;
    i64 bountyTotal = 0;
    for (const Enemy &enemy : enemies) {
        threats.push_back(enemy.threat);
        bountyTotal += enemy.bounty;
        if (enemy.hull > 0) {
            hulls.push_back(enemy.hull);
        }
    }
    sort(threats.begin(), threats.end());
    sort(hulls.begin(), hulls.end());
    metrics.total = static_cast<i64>(enemies.size());
    metrics.alive = static_cast<i64>(hulls.size());
    metrics.destroyed = metrics.total - metrics.alive;
    if (!hulls.empty()) {
        i64 total = 0;
        for (i64 hull : hulls) {
            total += hull;
        }
        metrics.meanHull = total / metrics.alive;
        size_t middle = hulls.size() / 2;
        metrics.medianHull = hulls.size() % 2 == 1
            ? hulls[middle]
            : (hulls[middle - 1] + hulls[middle]) / 2;
    }
    if (!threats.empty()) {
        i64 rank = (9 * static_cast<i64>(threats.size()) + 9) / 10;
        metrics.p90Threat = threats[static_cast<size_t>(max<i64>(0, rank - 1))];
        metrics.maxThreat = threats.back();
    }
    if (metrics.total > 0) {
        metrics.meanBounty = bountyTotal / metrics.total;
    }
    if (metrics.meanHull > 0) {
        for (i64 hull : hulls) {
            if (hull > metrics.meanHull * 2) {
                metrics.outliers += 1;
            }
        }
    }
    return metrics;
}

string MetricsCalculator::header(const World &world, const MetricsSummary &metrics,
                                 i64 matched, i64 shown) const {
    ostringstream out;
    out << "OK REPORT callsign=" << world.callsign << " tick=" << world.tick
        << " score=" << world.score << " hull=" << world.hull
        << " shield=" << world.shield << " energy=" << world.energy
        << " credits=" << world.credits << " total=" << metrics.total
        << " alive=" << metrics.alive << " destroyed=" << metrics.destroyed
        << " match=" << matched << " shown=" << shown
        << " mean_hull=" << metrics.meanHull << " median_hull=" << metrics.medianHull
        << " p90_threat=" << metrics.p90Threat << " max_threat=" << metrics.maxThreat
        << " mean_bounty=" << metrics.meanBounty << " outliers=" << metrics.outliers;
    return out.str();
}

string MetricsCalculator::row(const Enemy &enemy) const {
    ostringstream out;
    out << "ROW id=" << enemy.id << " hull=" << enemy.hull << " threat=" << enemy.threat
        << " bounty=" << enemy.bounty << " state=" << enemyState(enemy);
    return out.str();
}
