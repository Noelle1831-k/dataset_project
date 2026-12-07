#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::median_score(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 engine::percentile90(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(9 * ordered.size()) / 10];
}

string engine::modal_action(const vector<Clip> &clips) {
    map<string, i64> counts;
    for (const Clip &clip : clips) ++counts[clip.action];
    if (counts.empty()) return "NONE";
    string best;
    i64 best_count = -1;
    for (const auto &entry : counts) {
        if (entry.second > best_count
            || (entry.second == best_count && entry.first < best)) {
            best = entry.first;
            best_count = entry.second;
        }
    }
    return best;
}

vector<string> engine::report_lines(const vector<Clip> &clips) {
    const i64 count = static_cast<i64>(clips.size());
    if (count == 0) {
        return {"COUNT 0",
                "SUMMARY count=0 total_dur=0 mean_score=0 median_score=0 p90_score=0 top_action=NONE"};
    }
    i64 total_dur = 0;
    i64 total_score = 0;
    vector<i64> scores;
    for (const Clip &clip : clips) {
        total_dur += clip.dur;
        total_score += clip.score;
        scores.push_back(clip.score);
    }
    return {"COUNT " + to_string(count),
            "SUMMARY count=" + to_string(count) + " total_dur=" + to_string(total_dur)
            + " mean_score=" + to_string(total_score / count)
            + " median_score=" + to_string(median_score(scores))
            + " p90_score=" + to_string(percentile90(scores))
            + " top_action=" + modal_action(clips)};
}
