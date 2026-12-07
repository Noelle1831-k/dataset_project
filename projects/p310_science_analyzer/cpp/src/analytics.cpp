#include "app.hpp"

#include <algorithm>
#include <cstdlib>

long long truncDiv(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    bool negative = (numerator < 0) != (denominator < 0);
    long long left = std::llabs(numerator);
    long long right = std::llabs(denominator);
    long long quotient = left / right;
    return negative ? -quotient : quotient;
}

long long medianOfSorted(const std::vector<long long> &values) {
    std::size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    std::size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return truncDiv(values[middle - 1] + values[middle], 2);
}

Statistics computeStats(Store &store, const std::string &metric) {
    std::vector<Item> items = storeForMetric(store, metric);
    long long count = static_cast<long long>(items.size());
    if (count == 0) {
        return Statistics{0, 0, 0, 0, 0, 0};
    }
    long long total = 0;
    long long minimum = items[0].value;
    long long maximum = items[0].value;
    for (const Item &item : items) {
        total += item.value;
        if (item.value < minimum) {
            minimum = item.value;
        }
        if (item.value > maximum) {
            maximum = item.value;
        }
    }
    rankSortAscending(items);
    std::vector<long long> values;
    values.reserve(items.size());
    for (const Item &item : items) {
        values.push_back(item.value);
    }
    long long mean = truncDiv(total, count);
    long long median = medianOfSorted(values);
    return Statistics{count, total, minimum, maximum, mean, median};
}

std::vector<std::string> analyticsStats(Store &store, const std::string &metric) {
    Statistics stats = computeStats(store, metric);
    std::vector<std::string> fields;
    fields.push_back(metric);
    fields.push_back(std::to_string(stats.count));
    fields.push_back(std::to_string(stats.total));
    fields.push_back(std::to_string(stats.minimum));
    fields.push_back(std::to_string(stats.maximum));
    fields.push_back(std::to_string(stats.mean));
    fields.push_back(std::to_string(stats.median));
    std::string line = "STATS";
    for (const std::string &field : fields) {
        line += " " + field;
    }
    return {line};
}

std::vector<std::string> analyticsOutliers(Store &store,
                                           const std::string &metric,
                                           long long factor) {
    std::vector<Item> items = storeForMetric(store, metric);
    std::vector<Item> ordered = items;
    rankSortAscending(ordered);
    std::vector<long long> values;
    for (const Item &item : ordered) {
        values.push_back(item.value);
    }
    long long center = medianOfSorted(values);
    std::vector<long long> deviations;
    for (long long value : values) {
        deviations.push_back(std::llabs(value - center));
    }
    std::sort(deviations.begin(), deviations.end());
    long long mad = medianOfSorted(deviations);
    long long threshold = factor * mad;
    std::vector<Item> flagged;
    for (const Item &item : items) {
        if (std::llabs(item.value - center) > threshold) {
            flagged.push_back(item);
        }
    }
    std::vector<Item> ranked = rankByDeviation(flagged, center);
    std::vector<std::string> lines;
    lines.push_back("OUTLIERS " + metric + " " + std::to_string(factor) + " " +
                    std::to_string(ranked.size()));
    for (const Item &item : ranked) {
        long long deviation = std::llabs(item.value - center);
        lines.push_back("OUT " + item.ident + " " + std::to_string(item.value) +
                        " " + std::to_string(deviation));
    }
    return lines;
}

std::vector<std::string> analyticsReport(Store &store) {
    std::vector<std::string> metrics = storeMetrics(store);
    std::vector<std::string> lines;
    lines.push_back("REPORT " + std::to_string(metrics.size()));
    for (const std::string &metric : metrics) {
        Statistics stats = computeStats(store, metric);
        std::string line = "METRIC " + metric + " " + std::to_string(stats.count);
        line += " " + std::to_string(stats.total);
        line += " " + std::to_string(stats.minimum);
        line += " " + std::to_string(stats.maximum);
        line += " " + std::to_string(stats.mean);
        lines.push_back(line);
    }
    return lines;
}
