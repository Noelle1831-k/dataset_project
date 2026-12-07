#include "common.hpp"

using namespace std;
using namespace engine;

string engine::entityLine(const Entity &entity, int children, const string &prefix) {
    string line = prefix;
    line += " id=" + entity.ident;
    line += " name=" + entity.name;
    line += " kind=" + entity.kind;
    line += " parent=" + entity.parent;
    line += " orbit_km=" + to_string(entity.orbitKm);
    line += " radius_km=" + to_string(entity.radiusKm);
    line += " period_days=" + to_string(entity.periodDays);
    if (children >= 0) {
        line += " children=" + to_string(children);
    }
    return line;
}

Stats engine::computeStats(const vector<i64> &values) {
    Stats stats;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    stats.count = ordered.size();
    if (ordered.empty()) {
        return stats;
    }
    for (i64 value : ordered) {
        stats.total += value;
    }
    stats.mean = stats.total / static_cast<i64>(stats.count);
    stats.median = ordered[(stats.count - 1) / 2];
    const size_t rawIndex = (90 * stats.count + 99) / 100 - 1;
    const size_t index = min(rawIndex, stats.count - 1);
    stats.p90 = ordered[index];
    stats.minimum = ordered.front();
    stats.maximum = ordered.back();
    return stats;
}

string engine::statsLine(const string &metric, const Stats &stats) {
    string line = "STATS metric=" + metric;
    line += " count=" + to_string(stats.count);
    line += " total=" + to_string(stats.total);
    line += " mean=" + to_string(stats.mean);
    line += " median=" + to_string(stats.median);
    line += " p90=" + to_string(stats.p90);
    line += " min=" + to_string(stats.minimum);
    line += " max=" + to_string(stats.maximum);
    return line;
}
