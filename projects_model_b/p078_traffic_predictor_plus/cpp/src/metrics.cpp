#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 MetricsCalculator::mean(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 MetricsCalculator::median(const vector<i64> &values) const {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 MetricsCalculator::percentile(const vector<i64> &values, i64 percent) const {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const i64 rank = (static_cast<i64>(ordered.size()) * percent + 99) / 100;
    const size_t index = static_cast<size_t>(max<i64>(0, rank - 1));
    return ordered[min(index, ordered.size() - 1)];
}

MetricsSnapshot MetricsCalculator::snapshot(const vector<Segment> &segments) const {
    vector<i64> scores;
    vector<i64> delays;
    MetricsSnapshot summary;
    summary.segments = static_cast<i64>(segments.size());
    for (const Segment &segment : segments) {
        scores.push_back(dom_congestion_bps(segment, 1));
        delays.push_back(dom_delay_sec(segment, 1));
        summary.total_volume += segment.volume_vph;
    }
    summary.mean_congestion = mean(scores);
    summary.median_congestion = median(scores);
    summary.p90_congestion = percentile(scores, 90);
    summary.mean_delay = mean(delays);
    return summary;
}

vector<string> met_format_report(const vector<Segment> &all_segments,
                                 size_t matched,
                                 const vector<Segment> &shown) {
    const MetricsCalculator calculator;
    const MetricsSnapshot summary = calculator.snapshot(all_segments);
    vector<string> lines = {
        "REPORT matched=" + to_string(matched) +
        " shown=" + to_string(shown.size()) +
        " segments=" + to_string(summary.segments) +
        " mean_congestion=" + to_string(summary.mean_congestion) +
        " median_congestion=" + to_string(summary.median_congestion) +
        " p90_congestion=" + to_string(summary.p90_congestion) +
        " mean_delay=" + to_string(summary.mean_delay) +
        " total_volume=" + to_string(summary.total_volume)
    };
    for (const Segment &segment : shown) {
        lines.push_back(
            "SEG id=" + segment.sid + " status=" + dom_status_name(segment.status) +
            " from=" + segment.origin + " to=" + segment.dest +
            " volume=" + to_string(segment.volume_vph) +
            " congestion_bps=" + to_string(dom_congestion_bps(segment, 1)) +
            " delay_sec=" + to_string(dom_delay_sec(segment, 1)) +
            " length_m=" + to_string(segment.length_m));
    }
    return lines;
}

}  // namespace engine
