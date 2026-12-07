#include "common.hpp"

using namespace std;

namespace engine {

i64 median_score(const vector<i64>& sorted_scores) {
    const size_t n = sorted_scores.size();
    if (n == 0) return 0;
    if (n % 2 == 1) return sorted_scores[n / 2];
    return (sorted_scores[n / 2 - 1] + sorted_scores[n / 2]) / 2;
}

i64 percentile90(const vector<i64>& sorted_scores) {
    const size_t n = sorted_scores.size();
    if (n == 0) return 0;
    const size_t rank = (9 * n + 9) / 10;
    return sorted_scores[rank - 1];
}

string summarize(const vector<Frame>& frames) {
    vector<i64> scores;
    scores.reserve(frames.size());
    i64 total_score = 0;
    i64 total_width = 0;
    i64 total_border = 0;
    for (const Frame& frame : frames) {
        const i64 score = frame.score();
        scores.push_back(score);
        total_score += score;
        total_width += frame.width;
        total_border += frame.border;
    }
    sort(scores.begin(), scores.end());
    const i64 n = static_cast<i64>(scores.size());
    const i64 mean = n == 0 ? 0 : total_score / n;
    const i64 minimum = n == 0 ? 0 : scores.front();
    const i64 maximum = n == 0 ? 0 : scores.back();
    return "REPORT frames=" + to_string(n) + " total_score=" + to_string(total_score)
        + " mean=" + to_string(mean) + " median=" + to_string(median_score(scores))
        + " p90=" + to_string(percentile90(scores)) + " min=" + to_string(minimum)
        + " max=" + to_string(maximum) + " total_width=" + to_string(total_width)
        + " total_border=" + to_string(total_border);
}

string detail(const Frame& frame, i64 revision) {
    return "REPORT " + frame.frame_id + " style=" + frame.style + " width="
        + to_string(frame.width) + " border=" + to_string(frame.border) + " effect="
        + frame.effect + " score=" + to_string(frame.score()) + " rev="
        + to_string(revision);
}

}  // namespace engine
