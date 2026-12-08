#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

i64 mean_score(const vector<i64> &scores) {
    if (scores.empty()) return 0;
    i64 total = 0;
    for (i64 score : scores) total += score;
    return total / static_cast<i64>(scores.size());
}

i64 median_score(vector<i64> scores) {
    if (scores.empty()) return 0;
    sort(scores.begin(), scores.end());
    const size_t middle = scores.size() / 2;
    if (scores.size() % 2 == 1) return scores[middle];
    return (scores[middle - 1] + scores[middle]) / 2;
}

}  // namespace

string met_summary_line(const vector<Photo> &photos) {
    vector<i64> scores;
    scores.reserve(photos.size());
    map<string, i64> styles{{"color", 0}, {"blur", 0}, {"gradient", 0}};
    i64 lowest = 0;
    i64 highest = 0;
    if (!photos.empty()) {
        lowest = photos.front().score;
        highest = photos.front().score;
    }
    for (const Photo &photo : photos) {
        scores.push_back(photo.score);
        styles[photo.bg_style] += 1;
        lowest = min(lowest, photo.score);
        highest = max(highest, photo.score);
    }
    return "OK SUMMARY count=" + to_string(photos.size()) +
           " mean_score=" + to_string(mean_score(scores)) +
           " median_score=" + to_string(median_score(scores)) +
           " min_score=" + to_string(lowest) +
           " max_score=" + to_string(highest) +
           " color=" + to_string(styles["color"]) +
           " blur=" + to_string(styles["blur"]) +
           " gradient=" + to_string(styles["gradient"]);
}

string met_report_line(const Photo &photo) {
    const i64 total = dom_total_px(photo);
    return "OK REPORT id=" + photo.photo_id +
           " width=" + to_string(photo.width) +
           " height=" + to_string(photo.height) +
           " subject_px=" + to_string(photo.subject_px) +
           " mask_px=" + to_string(photo.mask_px) +
           " score=" + to_string(photo.score) +
           " coverage_bp=" + to_string(dom_coverage_bp(photo.mask_px, total)) +
           " bg_style=" + photo.bg_style +
           " radius=" + to_string(photo.radius) +
           " tolerance=" + to_string(photo.tolerance) +
           " state=" + photo.state +
           " versions=" + to_string(photo.version);
}

}  // namespace engine
