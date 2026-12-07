#include "common.hpp"
using namespace std;
using namespace engine;

vector<i64> engine::all_scores(const Registry &registry) {
    vector<i64> scores;
    for (const Track &track : registry.tracks_sorted()) scores.push_back(compute_score(track));
    return scores;
}

i64 engine::percentile90(const vector<i64> &scores) {
    if (scores.empty()) return 0;
    vector<i64> ordered = scores;
    sort(ordered.begin(), ordered.end());
    size_t index = ((ordered.size() - 1) * 90) / 100;
    return ordered[index];
}

string engine::format_track(const Track &track) {
    return track.id + " lang=" + track.lang + " cues=" + to_string(track.cues)
        + " offset=" + to_string(track.offset) + " conf=" + to_string(track.confidence)
        + " score=" + to_string(compute_score(track)) + " status=" + classify_status(track);
}

string engine::format_report(const Registry &registry, const JournalLog &journal) {
    vector<i64> scores = all_scores(registry);
    i64 mean = 0;
    i64 median = 0;
    i64 minimum = 0;
    i64 maximum = 0;
    if (!scores.empty()) {
        i64 total = 0;
        for (i64 value : scores) total += value;
        mean = total / static_cast<i64>(scores.size());
        sort(scores.begin(), scores.end());
        size_t middle = scores.size() / 2;
        if (scores.size() % 2 == 1) median = scores[middle];
        else median = (scores[middle - 1] + scores[middle]) / 2;
        minimum = scores.front();
        maximum = scores.back();
    }
    i64 p90 = percentile90(scores);
    return "REPORT tracks=" + to_string(scores.size())
        + " mean_score=" + to_string(mean)
        + " median_score=" + to_string(median)
        + " p90_score=" + to_string(p90)
        + " min_score=" + to_string(minimum)
        + " max_score=" + to_string(maximum)
        + " created=" + to_string(registry.created_count())
        + " removed=" + to_string(registry.removed_count())
        + " history=" + to_string(journal.depth());
}

vector<string> engine::report_lines(const Registry &registry, const JournalLog &journal) {
    return {format_report(registry, journal)};
}
