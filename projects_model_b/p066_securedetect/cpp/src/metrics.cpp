#include "common.hpp"
using namespace std;
using namespace engine;

static i64 nearest_rank(const vector<i64>& ordered, i64 percentile) {
    const i64 count = static_cast<i64>(ordered.size());
    if (count == 0) {
        return 0;
    }
    i64 rank = (percentile * count + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    return ordered[static_cast<size_t>(rank - 1)];
}

ScoreStats engine::summarize(const vector<i64>& values) {
    ScoreStats stats;
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    const i64 count = static_cast<i64>(ordered.size());
    stats.mean = total / count;
    stats.median = ordered[static_cast<size_t>((count - 1) / 2)];
    stats.p95 = nearest_rank(ordered, 95);
    stats.maximum = ordered.back();
    stats.minimum = ordered.front();
    return stats;
}

string engine::render_report(const Registry& registry) {
    const Aggregates totals = count_records(registry);
    vector<i64> scores;
    scores.reserve(registry.records.size());
    for (const auto& entry : registry.records) {
        scores.push_back(entry.second.score());
    }
    const ScoreStats stats = summarize(scores);
    ostringstream line;
    line << "REPORT total=" << totals.total << " open=" << totals.open
         << " mitigated=" << totals.mitigated << " ignored=" << totals.ignored
         << " alerts=" << totals.alerts << " mean=" << stats.mean
         << " median=" << stats.median << " p95=" << stats.p95
         << " max=" << stats.maximum << " min=" << stats.minimum;
    return line.str();
}
