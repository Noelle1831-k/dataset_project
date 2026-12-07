#include "app.hpp"
#include <algorithm>

Stats compute_stats(Store &store) {
    std::vector<long long> values = live_durations(store);
    Stats stats;
    stats.count = static_cast<long long>(values.size());
    stats.total = 0;
    stats.mean = 0;
    stats.median = 0;
    stats.minimum = 0;
    stats.maximum = 0;
    if (values.empty()) {
        return stats;
    }
    for (std::size_t index = 0; index < values.size(); index += 1) {
        stats.total += values[index];
    }
    std::sort(values.begin(), values.end());
    stats.minimum = values.front();
    stats.maximum = values.back();
    stats.mean = stats.total / stats.count;
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        stats.median = values[middle];
    } else {
        stats.median = (values[middle - 1] + values[middle]) / 2;
    }
    return stats;
}

std::string stats_line(Store &store) {
    Stats stats = compute_stats(store);
    return "STATS count=" + std::to_string(stats.count) +
        " total=" + std::to_string(stats.total) +
        " mean=" + std::to_string(stats.mean) +
        " median=" + std::to_string(stats.median) +
        " min=" + std::to_string(stats.minimum) +
        " max=" + std::to_string(stats.maximum);
}
