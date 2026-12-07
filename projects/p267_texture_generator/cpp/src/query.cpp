#include "app.hpp"

namespace tg {

Stats layerStats(const Layer &layer) {
    Totals summary = totals(layer);
    Stats result;
    result.low = summary.low;
    result.high = summary.high;
    result.total = summary.total;
    int count = static_cast<int>(layer.pixels.size());
    std::vector<int> ordered = layer.pixels;
    std::sort(ordered.begin(), ordered.end());
    result.median = ordered[static_cast<std::size_t>((count - 1) / 2)];
    result.mean = static_cast<int>(summary.total / count);
    result.distinct = distinctCount(layer);
    result.sum = checksum(layer);
    return result;
}

Histogram layerHistogram(const Layer &layer) {
    Histogram result;
    for (int i = 0; i < BUCKETS; ++i) {
        result.counts[i] = 0;
    }
    for (std::size_t i = 0; i < layer.pixels.size(); ++i) {
        int index = layer.pixels[i] * BUCKETS / 256;
        if (index >= BUCKETS) {
            index = BUCKETS - 1;
        }
        result.counts[index] += 1;
    }
    return result;
}

std::string statsLine(const Layer &layer) {
    Stats stats = layerStats(layer);
    std::vector<std::string> parts;
    parts.push_back(layer.id);
    parts.push_back(std::to_string(stats.low));
    parts.push_back(std::to_string(stats.high));
    parts.push_back(std::to_string(stats.total));
    parts.push_back(std::to_string(stats.mean));
    parts.push_back(std::to_string(stats.median));
    parts.push_back(std::to_string(stats.distinct));
    parts.push_back(std::to_string(stats.sum));
    return okLine("STATS", parts);
}

std::string histLine(const Layer &layer) {
    Histogram histogram = layerHistogram(layer);
    std::vector<std::string> parts;
    parts.push_back(layer.id);
    for (int i = 0; i < BUCKETS; ++i) {
        parts.push_back(std::to_string(histogram.counts[i]));
    }
    return okLine("HIST", parts);
}

}
