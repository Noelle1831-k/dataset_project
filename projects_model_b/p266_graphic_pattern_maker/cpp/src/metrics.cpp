#include "common.hpp"
using namespace std;
using namespace engine;

static i64 mean_of(const vector<i64> &values) {
    if (values.empty()) return 0;
    i64 total = 0;
    for (i64 value : values) total += value;
    return total / static_cast<i64>(values.size());
}

static i64 median_of(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

static i64 p90_of(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t index = (9 * ordered.size() + 9) / 10 - 1;
    return ordered[index];
}

vector<string> engine::report_lines(const vector<Pattern> &patterns) {
    if (patterns.empty()) {
        return {"REPORT total=0",
                "REPORT scale_mean=0 scale_median=0 opacity_mean=0 opacity_p90=0 score_mean=0 high_impact=0 low_opacity=0",
                "REPORT top_motif=none"};
    }
    vector<i64> scales, opacities, scores;
    i64 high = 0, low = 0;
    map<string, i64> motifs;
    for (const Pattern &pattern : patterns) {
        scales.push_back(pattern.scale);
        opacities.push_back(pattern.opacity);
        scores.push_back(pattern.score);
        if (pattern.score >= HIGH_SCORE) high += 1;
        if (pattern.opacity < LOW_OPACITY) low += 1;
        motifs[pattern.motif] += 1;
    }
    string top;
    i64 best = -1;
    for (const auto &entry : motifs) {
        if (entry.second > best || (entry.second == best && entry.first < top)) {
            best = entry.second;
            top = entry.first;
        }
    }
    const string body = "scale_mean=" + to_string(mean_of(scales)) +
        " scale_median=" + to_string(median_of(scales)) +
        " opacity_mean=" + to_string(mean_of(opacities)) +
        " opacity_p90=" + to_string(p90_of(opacities)) +
        " score_mean=" + to_string(mean_of(scores)) +
        " high_impact=" + to_string(high) + " low_opacity=" + to_string(low);
    return {"REPORT total=" + to_string(patterns.size()), "REPORT " + body, "REPORT top_motif=" + top};
}

string engine::render_item(const Pattern &pattern) {
    return "ITEM id=" + pattern.pid + " motif=" + pattern.motif + " scale=" + to_string(pattern.scale) +
        " rotation=" + to_string(pattern.rotation) + " opacity=" + to_string(pattern.opacity) +
        " blend=" + pattern.blend + " tiles=" + to_string(pattern.tiles) + " rev=" + to_string(pattern.rev) +
        " score=" + to_string(pattern.score);
}
