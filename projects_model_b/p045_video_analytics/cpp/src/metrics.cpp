#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

i64 percentile_index(i64 n, i64 pct) {
    return (n - 1) * pct / 100;
}

}  // namespace

MetStats engine::met_rollup(const vector<i64> &values) {
    MetStats stats;
    stats.samples = static_cast<i64>(values.size());
    if (values.empty()) {
        return stats;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 total = 0;
    for (i64 value : ordered) {
        total += value;
    }
    stats.total = total;
    stats.mean = total / stats.samples;
    stats.median = ordered[static_cast<size_t>(percentile_index(stats.samples, 50))];
    stats.min = ordered.front();
    stats.max = ordered.back();
    stats.p90 = ordered[static_cast<size_t>(percentile_index(stats.samples, 90))];
    return stats;
}

MetStats engine::met_report(const Registry &registry, const string &metric,
                            const string *cls, vector<RankRow> &outliers) {
    vector<i64> values;
    for (const Feed *feed : registry.ordered()) {
        values.push_back(srch_value(*feed, metric, cls));
    }
    MetStats stats = met_rollup(values);
    outliers = srch_outliers(registry, metric, cls, stats.mean);
    stats.outliers = static_cast<i64>(outliers.size());
    return stats;
}

string engine::met_filter_header(i64 matched) {
    return "FILTER matched=" + to_string(matched);
}

string engine::met_feed_row(const Feed &feed, i64 count, i64 dwell, i64 motion) {
    return "FEED cam=" + feed.cam + " zone=" + feed.zone + " fps=" + to_string(feed.fps) +
           " conf=" + to_string(feed.conf) + " windows=" + to_string(feed.windows) +
           " count=" + to_string(count) + " dwell=" + to_string(dwell) +
           " motion=" + to_string(motion) + " alerts=" + to_string(feed.alerts);
}

string engine::met_leaderboard_header(const string &metric, i64 ranked) {
    return "LEADERBOARD metric=" + metric + " ranked=" + to_string(ranked);
}

string engine::met_rank(i64 position, const RankRow &row) {
    return "RANK pos=" + to_string(position) + " cam=" + row.cam + " value=" + to_string(row.value);
}

string engine::met_report_line(const string &metric, const MetStats &stats) {
    if (stats.samples == 0) {
        return "REPORT metric=" + metric + " samples=0";
    }
    return "REPORT metric=" + metric + " samples=" + to_string(stats.samples) +
           " total=" + to_string(stats.total) + " mean=" + to_string(stats.mean) +
           " median=" + to_string(stats.median) + " min=" + to_string(stats.min) +
           " max=" + to_string(stats.max) + " p90=" + to_string(stats.p90) +
           " outliers=" + to_string(stats.outliers);
}

string engine::met_outlier(const RankRow &row) {
    return "OUTLIER cam=" + row.cam + " value=" + to_string(row.value);
}
