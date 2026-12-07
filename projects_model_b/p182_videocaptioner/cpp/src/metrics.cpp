#include "common.hpp"

using namespace std;
using namespace engine;

Aggregate engine::aggregate(const vector<int> &confidences) {
    vector<int> values = confidences;
    sort(values.begin(), values.end());
    Aggregate agg;
    agg.count = static_cast<i64>(values.size());
    if (values.empty()) {
        return agg;
    }
    i64 total = 0;
    for (int value : values) {
        total += value;
    }
    i64 middle = agg.count / 2;
    if (agg.count % 2 == 1) {
        agg.median = values[static_cast<size_t>(middle)];
    } else {
        agg.median = (values[static_cast<size_t>(middle - 1)] +
                      values[static_cast<size_t>(middle)]) / 2;
    }
    agg.total = total;
    agg.avg = total / agg.count;
    agg.p95 = values[static_cast<size_t>((95 * agg.count + 99) / 100 - 1)];
    int q1 = values[static_cast<size_t>((agg.count + 3) / 4 - 1)];
    int q3 = values[static_cast<size_t>((3 * agg.count + 2) / 4 - 1)];
    i64 iqr = static_cast<i64>(q3) - q1;
    i64 low = static_cast<i64>(q1) - (3 * iqr) / 2;
    i64 high = static_cast<i64>(q3) + (3 * iqr) / 2;
    for (int value : values) {
        if (static_cast<i64>(value) < low || static_cast<i64>(value) > high) {
            agg.outliers += 1;
        }
    }
    agg.minimum = values.front();
    agg.maximum = values.back();
    return agg;
}

string engine::cue_line(const Track &track, const Cue &cue) {
    ostringstream out;
    out << "CUE track=" << track.track_id << " start=" << cue.start_ms
        << " end=" << cue.end_ms << " dur=" << cue.duration()
        << " conf=" << cue.confidence << " size=" << cue.size
        << " color=" << cue.color << " text=" << cue.text;
    return out.str();
}

string engine::summary_line(size_t tracks, size_t cues, i64 total_duration,
                            const Aggregate &agg) {
    ostringstream out;
    out << "OK REPORT tracks=" << tracks << " cues=" << cues
        << " total_duration_ms=" << total_duration
        << " avg_conf=" << agg.avg << " median_conf=" << agg.median
        << " p95_conf=" << agg.p95 << " outliers=" << agg.outliers;
    return out.str();
}

string engine::track_line(const Track &track, const Aggregate &agg) {
    ostringstream out;
    out << "OK REPORT track=" << track.track_id << " lang=" << track.lang
        << " duration_ms=" << track.duration_ms << " cues=" << track.cue_count()
        << " total_duration_ms=" << track.total_duration()
        << " avg_conf=" << agg.avg << " median_conf=" << agg.median
        << " min_conf=" << agg.minimum << " max_conf=" << agg.maximum;
    return out.str();
}

string engine::rank_line(int position, const Track &track) {
    ostringstream out;
    out << "RANK pos=" << position << " track=" << track.track_id
        << " cues=" << track.cue_count() << " avg_conf=" << track.average_conf()
        << " total_duration_ms=" << track.total_duration();
    return out.str();
}
