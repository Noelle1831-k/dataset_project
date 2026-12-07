#include "common.hpp"

using namespace std;

namespace engine {

i64 isqrt(i64 value) {
    if (value < 0) {
        return 0;
    }
    i64 low = 0;
    i64 high = value + 1;
    while (low + 1 < high) {
        const i64 mid = low + (high - low) / 2;
        if (mid * mid <= value) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return low;
}

i64 percentile(const vector<i64> &values, i64 pct) {
    if (values.empty()) {
        return 0;
    }
    const i64 index = (static_cast<i64>(values.size()) - 1) * pct / 100;
    return values[static_cast<size_t>(index)];
}

Stats computeStats(const vector<i64> &sums) {
    vector<i64> values = sums;
    sort(values.begin(), values.end());
    Stats stats;
    stats.n = static_cast<i64>(values.size());
    i64 total = 0;
    i64 squares = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
        squares += values[i] * values[i];
    }
    stats.mean = total / stats.n;
    if (stats.n % 2 == 1) {
        stats.median = values[static_cast<size_t>(stats.n / 2)];
    } else {
        stats.median = (values[static_cast<size_t>(stats.n / 2 - 1)] +
                        values[static_cast<size_t>(stats.n / 2)] ) / 2;
    }
    const i64 numerator = squares * stats.n - total * total;
    const i64 variance = numerator / (stats.n * stats.n);
    stats.minv = values.front();
    stats.maxv = values.back();
    stats.p25 = percentile(values, 25);
    stats.p75 = percentile(values, 75);
    stats.sd = isqrt(variance);
    return stats;
}

string formatStats(const Stats &stats) {
    return "STATS N=" + to_string(stats.n) + " MEAN=" + to_string(stats.mean) +
           " MEDIAN=" + to_string(stats.median) + " MIN=" + to_string(stats.minv) +
           " MAX=" + to_string(stats.maxv) + " P25=" + to_string(stats.p25) +
           " P75=" + to_string(stats.p75) + " SD=" + to_string(stats.sd);
}

}
