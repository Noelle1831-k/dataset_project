#include "common.hpp"

using namespace std;

namespace engine {

static i64 mean_int(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

static i64 lower_median(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

static i64 percentile_nearest(const vector<i64> &values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 rank = (percent * static_cast<i64>(ordered.size()) + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > static_cast<i64>(ordered.size())) rank = static_cast<i64>(ordered.size());
    return ordered[static_cast<size_t>(rank) - 1];
}

Stats evaluate_metrics(const vector<Frame> &frames) {
    vector<i64> ratings;
    vector<i64> areas;
    for (const Frame &frame : frames) {
        ratings.push_back(frame.rating);
        areas.push_back(frame.area());
    }
    Stats stats;
    stats.count = static_cast<i64>(frames.size());
    stats.mean_rating = mean_int(ratings);
    stats.median_rating = lower_median(ratings);
    stats.p90_rating = percentile_nearest(ratings, 90);
    if (!areas.empty()) {
        stats.min_area = *min_element(areas.begin(), areas.end());
        stats.max_area = *max_element(areas.begin(), areas.end());
    }
    stats.mean_area = mean_int(areas);
    return stats;
}

string format_stats(const vector<Frame> &frames) {
    Stats stats = evaluate_metrics(frames);
    return "STATS count=" + to_string(stats.count) +
        " mean_rating=" + to_string(stats.mean_rating) +
        " median_rating=" + to_string(stats.median_rating) +
        " p90_rating=" + to_string(stats.p90_rating) +
        " min_area=" + to_string(stats.min_area) +
        " max_area=" + to_string(stats.max_area) +
        " mean_area=" + to_string(stats.mean_area);
}

} // namespace engine
