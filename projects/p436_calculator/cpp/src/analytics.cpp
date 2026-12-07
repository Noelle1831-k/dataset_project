#include "app.hpp"

using namespace std;

long long median_of(vector<long long> values) {
    int n = (int)values.size();
    if (n == 0) {
        return 0;
    }
    sort(values.begin(), values.end());
    int mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return trunc_div(values[mid - 1] + values[mid], 2);
}

Stats summary(Store &store) {
    Stats stats;
    vector<pair<string, long long> > items = store.items();
    stats.count = (long long)items.size();
    if (stats.count == 0) {
        stats.sum = 0;
        stats.min_value = 0;
        stats.max_value = 0;
        stats.mean = 0;
        stats.median = 0;
        return stats;
    }
    long long total = 0;
    long long low = items[0].second;
    long long high = items[0].second;
    vector<long long> values;
    for (int i = 0; i < (int)items.size(); i += 1) {
        long long value = items[i].second;
        total += value;
        values.push_back(value);
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    stats.sum = total;
    stats.min_value = low;
    stats.max_value = high;
    stats.mean = trunc_div(total, stats.count);
    stats.median = median_of(values);
    return stats;
}

string format_stats(const Stats &stats) {
    string line = "OK STATS";
    line += " " + to_string(stats.count);
    line += " " + to_string(stats.sum);
    line += " " + to_string(stats.min_value);
    line += " " + to_string(stats.max_value);
    line += " " + to_string(stats.mean);
    line += " " + to_string(stats.median);
    return line;
}
