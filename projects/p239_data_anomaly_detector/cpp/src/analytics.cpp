#include "app.hpp"

Stats computeStats(const Dataset &dataset) {
    Stats stats;
    std::vector<int> values = sortValues(dsValues(dataset));
    std::size_t n = values.size();
    if (n == 0) {
        stats.count = 0;
        stats.total = 0;
        stats.minimum = 0;
        stats.maximum = 0;
        stats.mean = 0;
        stats.median = 0;
        stats.mad = 0;
        stats.p10 = 0;
        stats.p90 = 0;
        return stats;
    }
    long long total = 0;
    for (std::size_t index = 0; index < values.size(); index += 1) {
        total += values[index];
    }
    int median = medianOf(values);
    std::vector<int> deviations;
    for (std::size_t index = 0; index < values.size(); index += 1) {
        deviations.push_back(std::abs(values[index] - median));
    }
    std::vector<int> sortedDev = sortValues(deviations);
    stats.count = static_cast<int>(n);
    stats.total = total;
    stats.minimum = values[0];
    stats.maximum = values[n - 1];
    stats.mean = static_cast<int>(truncDiv(total, static_cast<long long>(n)));
    stats.median = median;
    stats.mad = medianOf(sortedDev);
    stats.p10 = percentileAt(values, 10);
    stats.p90 = percentileAt(values, 90);
    return stats;
}

std::vector<Anomaly> deviationScores(const Dataset &dataset, long long alpha) {
    std::vector<int> values = sortValues(dsValues(dataset));
    int median = medianOf(values);
    std::vector<int> deviations;
    for (std::size_t index = 0; index < values.size(); index += 1) {
        deviations.push_back(std::abs(values[index] - median));
    }
    std::vector<int> sortedDev = sortValues(deviations);
    int mad = medianOf(sortedDev);
    std::vector<Anomaly> hits;
    std::vector<Record> pairs = dsPairs(dataset);
    for (std::size_t index = 0; index < pairs.size(); index += 1) {
        long long deviation = std::abs(pairs[index].value - median);
        long long score = scoreOf(deviation, mad);
        if (score >= alpha) {
            Anomaly hit;
            hit.id = pairs[index].id;
            hit.value = pairs[index].value;
            hit.score = score;
            hits.push_back(hit);
        }
    }
    return hits;
}

std::pair<std::size_t, std::vector<Anomaly> > detect(const Dataset &dataset, long long alpha, std::size_t limit) {
    std::vector<Anomaly> hits = deviationScores(dataset, alpha);
    std::vector<Anomaly> shown = rankScores(hits, limit);
    return std::make_pair(hits.size(), shown);
}

std::string formatStats(const Stats &stats) {
    std::string text = "STATS";
    text += " " + std::to_string(stats.count);
    text += " " + std::to_string(stats.total);
    text += " " + std::to_string(stats.minimum);
    text += " " + std::to_string(stats.maximum);
    text += " " + std::to_string(stats.mean);
    text += " " + std::to_string(stats.median);
    text += " " + std::to_string(stats.mad);
    text += " " + std::to_string(stats.p10);
    text += " " + std::to_string(stats.p90);
    return text;
}

std::vector<std::string> formatAnomaly(std::size_t found, const std::vector<Anomaly> &shown) {
    std::vector<std::string> lines;
    lines.push_back("ANOM " + std::to_string(found) + " " + std::to_string(shown.size()));
    for (std::size_t index = 0; index < shown.size(); index += 1) {
        std::string line = shown[index].id + " " + std::to_string(shown[index].value);
        line += " " + std::to_string(shown[index].score);
        lines.push_back(line);
    }
    return lines;
}

int clampValue(int value) {
    if (value < kValueMin) {
        return kValueMin;
    }
    if (value > kValueMax) {
        return kValueMax;
    }
    return value;
}
