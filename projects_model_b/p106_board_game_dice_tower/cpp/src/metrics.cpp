#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::met_median(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

Stats engine::met_compute(const vector<Roll> &rolls) {
    Stats stats;
    if (rolls.empty()) {
        return stats;
    }
    vector<i64> totals;
    i64 sum = 0;
    i64 maximum = 0;
    i64 perfect = 0;
    for (const Roll &roll : rolls) {
        totals.push_back(roll.total);
        sum += roll.total;
        if (roll.total > maximum) {
            maximum = roll.total;
        }
        if (roll.perfect) {
            perfect += 1;
        }
    }
    stats.count = static_cast<i64>(totals.size());
    stats.sum = sum;
    stats.mean_bp = sum * 10000 / stats.count;
    stats.median = met_median(totals);
    stats.maximum = maximum;
    stats.perfect = perfect;
    return stats;
}

string engine::met_stats_line(const Stats &stats) {
    return "STATS rolls=" + to_string(stats.count)
        + " sum=" + to_string(stats.sum)
        + " mean_bp=" + to_string(stats.mean_bp)
        + " median=" + to_string(stats.median)
        + " max=" + to_string(stats.maximum)
        + " perfect=" + to_string(stats.perfect);
}
