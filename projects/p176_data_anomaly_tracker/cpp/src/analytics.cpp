#include "app.hpp"

std::string range_summary(const std::vector<Point> &points, long long *count,
                          long long *low, long long *high, long long *mean) {
    *count = static_cast<long long>(points.size());
    if (points.empty()) {
        *low = 0;
        *high = 0;
        *mean = 0;
        return "-";
    }
    *low = points[0].value;
    *high = points[0].value;
    long long total = 0;
    for (std::size_t i = 0; i < points.size(); i += 1) {
        long long value = points[i].value;
        total += value;
        if (value < *low) {
            *low = value;
        }
        if (value > *high) {
            *high = value;
        }
    }
    *mean = trunc_div(total, *count);
    return std::to_string(*mean);
}

std::string global_stats(State &state) {
    long long points = 0;
    for (auto it = state.series.begin(); it != state.series.end(); ++it) {
        points += static_cast<long long>(it->second.points.size());
    }
    long long unacked = 0;
    long long score = 0;
    for (std::size_t i = 0; i < state.anomalies.size(); i += 1) {
        score += state.anomalies[i].score;
        if (!state.anomalies[i].acked) {
            unacked += 1;
        }
    }
    std::string out = "OK STATS series=" + std::to_string(state.series.size());
    out += " points=" + std::to_string(points);
    out += " anomalies=" + std::to_string(state.anomalies.size());
    out += " unacked=" + std::to_string(unacked);
    out += " score=" + std::to_string(score);
    return out;
}
