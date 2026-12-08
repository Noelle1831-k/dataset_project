#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

i64 met_mean(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

i64 met_median(const vector<i64> &values) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    if (ordered.empty()) return 0;
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 met_percentile(const vector<i64> &values, i64 percent) {
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    if (ordered.empty()) return 0;
    i64 index = (static_cast<i64>(ordered.size()) * percent + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index >= static_cast<i64>(ordered.size())) {
        index = static_cast<i64>(ordered.size()) - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

View met_view(const Track &track) {
    return dom_visual(track);
}

string met_format_row(const View &view) {
    return "ROW id=" + view.id + " score=" + to_string(view.score) +
           " peak=" + to_string(view.peak) + " energy=" + to_string(view.energy) +
           " complexity=" + to_string(view.complexity) + " band=" + view.band;
}

string met_format_track(const View &view) {
    return "TRACK id=" + view.id + " bpm=" + to_string(view.bpm) +
           " duration=" + to_string(view.duration) + " style=" + view.style +
           " color=" + view.color + " zoom=" + to_string(view.zoom) +
           " score=" + to_string(view.score) + " peak=" + to_string(view.peak) +
           " energy=" + to_string(view.energy) +
           " complexity=" + to_string(view.complexity) +
           " band=" + view.band + " low=" + to_string(view.low) +
           " mid=" + to_string(view.mid) + " high=" + to_string(view.high);
}

vector<string> met_aggregate_lines(const Registry &repository) {
    vector<Track> tracks = repository.all_tracks();
    vector<View> rows;
    vector<i64> scores;
    vector<i64> peaks;
    i64 energy_total = 0;
    i64 complexity_max = 0;
    i64 focus_low = 0;
    i64 focus_mid = 0;
    i64 focus_high = 0;
    for (const Track &track : tracks) {
        View view = met_view(track);
        rows.push_back(view);
        scores.push_back(view.score);
        peaks.push_back(view.peak);
        energy_total += view.energy;
        if (view.complexity > complexity_max) complexity_max = view.complexity;
        if (view.band == "low") ++focus_low;
        else if (view.band == "mid") ++focus_mid;
        else ++focus_high;
    }
    string first = "REPORT tracks=" + to_string(rows.size()) +
        " score_mean=" + to_string(met_mean(scores)) +
        " score_median=" + to_string(met_median(scores)) +
        " score_p90=" + to_string(met_percentile(scores, 90)) +
        " peak_mean=" + to_string(met_mean(peaks)) +
        " energy_total=" + to_string(energy_total) +
        " complexity_max=" + to_string(complexity_max) +
        " focus_low=" + to_string(focus_low) +
        " focus_mid=" + to_string(focus_mid) +
        " focus_high=" + to_string(focus_high);
    vector<string> styles = kStyles;
    sort(styles.begin(), styles.end());
    string style_line = "STYLE ";
    for (size_t index = 0; index < styles.size(); ++index) {
        i64 count = 0;
        for (const View &row : rows) if (row.style == styles[index]) ++count;
        if (index) style_line += " ";
        style_line += styles[index] + "=" + to_string(count);
    }
    vector<string> colors = kColors;
    sort(colors.begin(), colors.end());
    string color_line = "COLOR ";
    for (size_t index = 0; index < colors.size(); ++index) {
        i64 count = 0;
        for (const View &row : rows) if (row.color == colors[index]) ++count;
        if (index) color_line += " ";
        color_line += colors[index] + "=" + to_string(count);
    }
    return {first, style_line, color_line};
}

}
