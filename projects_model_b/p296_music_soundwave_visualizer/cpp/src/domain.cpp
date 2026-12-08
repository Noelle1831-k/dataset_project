#include "common.hpp"

#include <algorithm>
#include <map>

using namespace std;

namespace engine {

const vector<string> kStyles = {"wave", "bar", "radial", "particle"};
const vector<string> kColors = {"amber", "cyan", "magenta", "lime", "ice"};

static bool contains(const vector<string> &items, const string &value) {
    return find(items.begin(), items.end(), value) != items.end();
}

static void style_factors(const string &style, i64 &low, i64 &mid, i64 &high) {
    static const map<string, vector<i64>> factors = {
        {"wave", {9, 13, 6}}, {"bar", {6, 11, 10}},
        {"radial", {11, 8, 8}}, {"particle", {5, 15, 7}}};
    auto found = factors.find(style);
    if (found == factors.end()) throw CliError("ARG");
    low = found->second[0];
    mid = found->second[1];
    high = found->second[2];
}

static i64 color_bias(const string &color) {
    static const map<string, i64> biases = {
        {"amber", 3}, {"cyan", 7}, {"magenta", 11}, {"lime", 5}, {"ice", 13}};
    auto found = biases.find(color);
    if (found == biases.end()) throw CliError("ARG");
    return found->second;
}

i64 dom_checksum(const string &track_id) {
    i64 total = 0;
    for (char ch : track_id) {
        total = (total * 131 + static_cast<unsigned char>(ch)) % 100003;
    }
    return total;
}

Track dom_make_track(const string &track_id, i64 bpm, i64 duration,
                     const string &style, const string &color, i64 zoom) {
    if (track_id.empty() || track_id.size() > 16) throw CliError("ARG");
    if (!contains(kStyles, style) || !contains(kColors, color)) {
        throw CliError("ARG");
    }
    if (bpm < 40 || bpm > 240) throw CliError("RANGE");
    if (duration < 1000 || duration > 600000) throw CliError("RANGE");
    if (zoom < 50 || zoom > 200) throw CliError("RANGE");
    Track track;
    track.id = track_id;
    track.bpm = bpm;
    track.duration = duration;
    track.style = style;
    track.color = color;
    track.zoom = zoom;
    return track;
}

View dom_visual(const Track &track) {
    i64 low_factor = 0;
    i64 mid_factor = 0;
    i64 high_factor = 0;
    style_factors(track.style, low_factor, mid_factor, high_factor);
    i64 seed = dom_checksum(track.id);
    i64 bias = color_bias(track.color);
    i64 low = (track.bpm * 19 + seed / 7 + seed % 11 + bias * 11 +
               low_factor * 13) % 1000;
    i64 mid = (track.duration / 100 + seed / 13 + mid_factor * 17 +
               track.zoom * 7 + bias * 5) % 1000;
    i64 high = (track.bpm * 7 + track.duration / 133 + seed / 29 +
                high_factor * 19 + bias * 17) % 1000;
    i64 factor_total = low_factor + mid_factor + high_factor;
    i64 raw = low * 5 + mid * 3 + high * 2 + track.bpm * 13 +
              track.zoom * 17 + bias * 29 + factor_total * 31 + seed % 211;
    View view;
    view.id = track.id;
    view.bpm = track.bpm;
    view.duration = track.duration;
    view.style = track.style;
    view.color = track.color;
    view.zoom = track.zoom;
    view.score = (raw * 10000) / 20000;
    view.peak = max(low, max(mid, high));
    view.energy = low + mid + high;
    view.complexity = factor_total * 3 + bias + (seed % 97) / 9;
    view.low = low;
    view.mid = mid;
    view.high = high;
    view.band = (low >= mid && low >= high) ? "low" : (high >= mid ? "high" : "mid");
    return view;
}

}
