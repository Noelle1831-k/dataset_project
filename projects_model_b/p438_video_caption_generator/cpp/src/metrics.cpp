#include "common.hpp"
using namespace std;
using namespace engine;

i64 MetricsCalculator::mean(const vector<i64>& values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 MetricsCalculator::median(const vector<i64>& values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 MetricsCalculator::percentile(const vector<i64>& values, i64 percent) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    i64 rank = (percent * static_cast<i64>(ordered.size()) + 99) / 100;
    if (rank < 1) rank = 1;
    if (rank > static_cast<i64>(ordered.size())) rank = static_cast<i64>(ordered.size());
    return ordered[static_cast<size_t>(rank - 1)];
}

map<string, i64> MetricsCalculator::summary(const vector<const Video*>& videos) {
    vector<i64> coverages;
    for (const Video* video : videos) coverages.push_back(video->coverage_bp());
    map<string, i64> stats;
    stats["count"] = static_cast<i64>(videos.size());
    stats["mean_cov_bp"] = mean(coverages);
    stats["median_cov_bp"] = median(coverages);
    return stats;
}

string engine::report_line(const Video& video) {
    const vector<const Video*> one = {&video};
    const map<string, i64> stats = MetricsCalculator::summary(one);
    return "REPORT vid=" + video.vid + " dur_ms=" + to_string(video.dur_ms) +
           " cues=" + to_string(video.cues.size()) + " cov_bp=" +
           to_string(stats.at("mean_cov_bp")) + " chars=" + to_string(video.chars()) +
           " gaps=" + to_string(video.gaps());
}

string engine::rank_line(i64 position, const Video& video) {
    return "RANK " + to_string(position) + " vid=" + video.vid +
           " cues=" + to_string(video.cues.size()) + " cov_bp=" +
           to_string(video.coverage_bp()) + " chars=" + to_string(video.chars());
}

vector<string> engine::leaderboard_lines(const vector<const Video*>& selected) {
    vector<string> lines;
    if (selected.empty()) {
        lines.push_back("LEADERBOARD empty");
        return lines;
    }
    for (size_t index = 0; index < selected.size(); ++index) {
        lines.push_back(rank_line(static_cast<i64>(index + 1), *selected[index]));
    }
    const map<string, i64> stats = MetricsCalculator::summary(selected);
    lines.push_back("END count=" + to_string(stats.at("count")) +
                    " mean_cov_bp=" + to_string(stats.at("mean_cov_bp")));
    return lines;
}

string engine::error_line(const string& code) {
    return "ERR " + code;
}
