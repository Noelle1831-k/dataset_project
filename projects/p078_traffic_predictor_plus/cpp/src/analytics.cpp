#include "app.hpp"

std::vector<int> collectScores(const Store &store, int hour) {
    std::vector<int> scores;
    std::vector<Segment> segments = store.allSegments();
    for (std::size_t i = 0; i < segments.size(); i += 1) {
        scores.push_back(predictScore(segments[i], hour));
    }
    return scores;
}

int integerMean(const std::vector<int> &values) {
    long long total = 0;
    for (std::size_t i = 0; i < values.size(); i += 1) {
        total += values[i];
    }
    if (values.empty()) {
        return 0;
    }
    return static_cast<int>(total / static_cast<long long>(values.size()));
}

int integerMedian(const std::vector<int> &values) {
    if (values.empty()) {
        return 0;
    }
    std::vector<int> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    std::size_t count = ordered.size();
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    int lower = ordered[count / 2 - 1];
    int upper = ordered[count / 2];
    return (lower + upper) / 2;
}

int peakScore(const std::vector<int> &values) {
    int peak = 0;
    for (std::size_t i = 0; i < values.size(); i += 1) {
        if (values[i] > peak) {
            peak = values[i];
        }
    }
    return peak;
}

std::string formatStats(const Store &store, int hour) {
    std::vector<int> scores = collectScores(store, hour);
    int count = store.size();
    int mean = integerMean(scores);
    int peak = peakScore(scores);
    int median = integerMedian(scores);
    std::string line = "STATS " + std::to_string(count) + " " +
                       std::to_string(store.obsTotal) + " " +
                       std::to_string(store.incTotal) + " " +
                       std::to_string(mean) + " " + std::to_string(peak) + " " +
                       std::to_string(median);
    return line;
}
