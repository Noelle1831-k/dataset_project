#include "common.hpp"

using namespace std;

namespace engine {

i64 meanInt(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 lowerMedian(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    return ordered[(ordered.size() - 1) / 2];
}

i64 percentile90(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const i64 raw = (static_cast<i64>(ordered.size()) * 90 + 99) / 100 - 1;
    const size_t index = static_cast<size_t>(max<i64>(0, raw));
    return ordered[index];
}

Summary summarize(const vector<Track> &tracks) {
    Summary summary;
    vector<i64> confidences;
    summary.count = static_cast<i64>(tracks.size());
    for (const auto &track : tracks) {
        confidences.push_back(track.confidence);
        if (track.confidence >= 8500) {
            ++summary.high;
        }
    }
    summary.mean_confidence = meanInt(confidences);
    summary.median_confidence = lowerMedian(confidences);
    summary.p90_confidence = percentile90(confidences);
    return summary;
}

string renderSummary(const Summary &summary) {
    return "SUMMARY count=" + to_string(summary.count) +
           " mean_confidence=" + to_string(summary.mean_confidence) +
           " median_confidence=" + to_string(summary.median_confidence) +
           " p90_confidence=" + to_string(summary.p90_confidence) +
           " high=" + to_string(summary.high);
}

string renderTrack(const Track &track) {
    return "TRACK " + track.id + " genre=" + track.genre +
           " confidence=" + to_string(track.confidence) +
           " energy=" + to_string(track.energy) +
           " tempo=" + to_string(track.tempo) + " tier=" + tierFor(track.confidence);
}

} // namespace engine
