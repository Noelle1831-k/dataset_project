#include "app.hpp"

#include <algorithm>

using namespace std;

Stats compute_stats(const vector<Segment> &segments) {
    Stats stats;
    stats.n = static_cast<int>(segments.size());
    stats.avg = 0;
    stats.median = 0;
    stats.max_score = 0;
    stats.delay_total = 0;
    stats.incident_total = 0;
    stats.counts = count_by_status(segments);
    if (stats.n == 0) {
        return stats;
    }
    vector<int> scores;
    for (const Segment &segment : segments) {
        scores.push_back(segment.score);
        stats.delay_total += segment.delay;
        stats.incident_total += segment.incidents;
    }
    sort(scores.begin(), scores.end());
    long long total = 0;
    for (int score : scores) {
        total += score;
    }
    stats.avg = static_cast<int>(total / stats.n);
    size_t middle = static_cast<size_t>(stats.n / 2);
    if (stats.n % 2 == 1) {
        stats.median = scores[middle];
    } else {
        stats.median = (scores[middle - 1] + scores[middle]) / 2;
    }
    stats.max_score = scores.back();
    return stats;
}

string format_stats(const Stats &stats) {
    string line = "STATS " + to_string(stats.n) + " " + to_string(stats.avg)
        + " " + to_string(stats.median) + " " + to_string(stats.max_score)
        + " " + to_string(stats.delay_total) + " "
        + to_string(stats.incident_total);
    line += " " + to_string(stats.counts.at("FREE"));
    line += " " + to_string(stats.counts.at("MODERATE"));
    line += " " + to_string(stats.counts.at("HEAVY"));
    line += " " + to_string(stats.counts.at("SEVERE"));
    return line;
}
