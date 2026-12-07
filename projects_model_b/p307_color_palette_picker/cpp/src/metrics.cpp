#include "common.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

Summary engine::met_rollup(const vector<Color> &colors) {
    Summary summary;
    summary.count = static_cast<i64>(colors.size());
    if (colors.empty()) {
        return summary;
    }
    i64 luminance_sum = 0;
    vector<i64> histogram(16, 0);
    for (const Color &color : colors) {
        summary.total += color.weight;
        luminance_sum += color.lum;
        histogram[static_cast<size_t>(color.bucket)] += color.weight;
    }
    vector<i64> luminances;
    luminances.reserve(colors.size());
    for (const Color &color : colors) {
        luminances.push_back(color.lum);
    }
    sort(luminances.begin(), luminances.end());
    summary.mean = luminance_sum / summary.count;
    summary.median = luminances[static_cast<size_t>((summary.count - 1) / 2)];
    i64 best = -1;
    for (size_t bucket = 0; bucket < histogram.size(); ++bucket) {
        if (histogram[bucket] > best) {
            best = histogram[bucket];
            summary.dominant = static_cast<i64>(bucket);
        }
    }
    return summary;
}

string engine::met_render_palette(const string &project_id,
                                  const vector<Color> &colors) {
    string body;
    for (const Color &color : colors) {
        if (!body.empty()) {
            body += ",";
        }
        body += dom_color_triplet(color);
    }
    if (body.empty()) {
        body = "-";
    }
    return "PALETTE " + project_id + " " +
           to_string(colors.size()) + " " + body;
}

string engine::met_render_metrics(const Summary &summary) {
    return "METRICS " + to_string(summary.count) + " " +
           to_string(summary.total) + " " + to_string(summary.mean) + " " +
           to_string(summary.median) + " " + to_string(summary.dominant);
}
