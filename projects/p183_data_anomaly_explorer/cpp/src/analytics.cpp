#include "app.hpp"

Stats describe(const Store &store, const std::string &metric) {
    Stats stats;
    std::vector<Point> items = collectMetric(store, metric);
    long long count = static_cast<long long>(items.size());
    stats.n = count;
    stats.sum = 0;
    stats.min_value = 0;
    stats.max_value = 0;
    stats.mean = 0;
    stats.median = 0;
    stats.mad = 0;
    stats.span = 0;
    stats.scale = 1;
    if (count == 0) {
        return stats;
    }
    long long total = 0;
    long long low = items[0].value;
    long long high = low;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        long long value = items[i].value;
        total += value;
        if (value < low) {
            low = value;
        }
        if (value > high) {
            high = value;
        }
    }
    long long mean = truncDiv(total, count);
    std::vector<long long> values;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        values.push_back(items[i].value);
    }
    std::sort(values.begin(), values.end());
    long long median = values[static_cast<std::size_t>((count - 1) / 2)];
    std::vector<long long> devs;
    for (std::size_t i = 0; i < values.size(); i += 1) {
        devs.push_back(deviation(values[i], mean));
    }
    std::sort(devs.begin(), devs.end());
    long long mad = devs[static_cast<std::size_t>((count - 1) / 2)];
    long long scale = mad > 1 ? mad : 1;
    stats.sum = total;
    stats.min_value = low;
    stats.max_value = high;
    stats.mean = mean;
    stats.median = median;
    stats.mad = mad;
    stats.span = high - low;
    stats.scale = scale;
    return stats;
}

std::string formatStats(const Stats &stats) {
    std::string text = "STATS " + std::to_string(stats.n);
    text += " " + std::to_string(stats.sum);
    text += " " + std::to_string(stats.min_value);
    text += " " + std::to_string(stats.max_value);
    text += " " + std::to_string(stats.mean);
    text += " " + std::to_string(stats.median);
    text += " " + std::to_string(stats.mad);
    text += " " + std::to_string(stats.span);
    return text;
}

long long deviation(long long value, long long mean) {
    long long delta = value - mean;
    return delta < 0 ? -delta : delta;
}

long long scoreBp(long long dev, long long scale) {
    long long divisor = scale > 0 ? scale : 1;
    return truncDiv(dev * 10000, divisor);
}
