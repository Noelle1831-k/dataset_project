#include "app.hpp"

using namespace std;

Stats summarize(const Store &store, int metric) {
    vector<int> values;
    for (const Athlete &athlete : store.athletes) {
        values.push_back(metricValue(athlete, metric));
    }
    Stats stats;
    stats.metric = metricName(metric);
    const int count = static_cast<int>(values.size());
    if (count == 0) {
        return stats;
    }
    int total = 0;
    int above = 0;
    for (int value : values) {
        total += value;
        if (value > 75) {
            above += 1;
        }
    }
    sort(values.begin(), values.end());
    stats.count = count;
    stats.sum = total;
    stats.min = values[0];
    stats.max = values[static_cast<size_t>(count - 1)];
    stats.mean = total / count;
    stats.median = values[static_cast<size_t>((count - 1) / 2)];
    stats.above75 = above;
    return stats;
}

string formatStats(const Stats &stats) {
    string line = "STATS metric=" + stats.metric;
    line += " count=" + to_string(stats.count);
    line += " sum=" + to_string(stats.sum);
    line += " min=" + to_string(stats.min);
    line += " max=" + to_string(stats.max);
    line += " mean=" + to_string(stats.mean);
    line += " median=" + to_string(stats.median);
    line += " above75=" + to_string(stats.above75);
    return line;
}
