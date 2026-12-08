#include "common.hpp"

namespace engine {
using namespace std;

namespace {

pair<int, int> bounds(const map<string, string> &args, const string &lower_key,
                      const string &upper_key, int low, int high) {
    const int lower = args.count(lower_key) != 0
        ? static_cast<int>(lex_range(args.at(lower_key), low, high)) : low;
    const int upper = args.count(upper_key) != 0
        ? static_cast<int>(lex_range(args.at(upper_key), low, high)) : high;
    if (lower > upper) {
        throw Fault{"RANGE"};
    }
    return {lower, upper};
}

}  // namespace

string srch_filter(const vector<Color> &colors, const vector<Token> &tokens) {
    const map<string, string> args = lex_args(
        tokens, {"min_sat", "max_sat", "min_light", "max_light",
                 "min_contrast", "max_contrast", "min_hue", "max_hue"});
    const pair<int, int> sat = bounds(args, "min_sat", "max_sat", 0, 100);
    const pair<int, int> light = bounds(args, "min_light", "max_light", 0, 100);
    const pair<int, int> contrast = bounds(args, "min_contrast", "max_contrast", 0, 100);
    const pair<int, int> hue = bounds(args, "min_hue", "max_hue", 0, 359);
    vector<string> kept;
    for (const Color &color : colors) {
        if (color.sat < sat.first || color.sat > sat.second) continue;
        if (color.light < light.first || color.light > light.second) continue;
        if (color.contrast < contrast.first || color.contrast > contrast.second) continue;
        if (color.hue >= hue.first && color.hue <= hue.second) {
            kept.push_back(color.ident);
        }
    }
    sort(kept.begin(), kept.end());
    return "FILTER count=" + to_string(kept.size()) + " ids=" + met_render_ids(kept);
}

string srch_leaderboard(const vector<Color> &colors, const vector<Token> &tokens) {
    const map<string, string> args = lex_args(tokens, {"metric", "limit"});
    if (args.count("metric") == 0) {
        throw Fault{"SYNTAX"};
    }
    const string metric = args.at("metric");
    const int limit = static_cast<int>(lex_range(
        args.count("limit") != 0 ? args.at("limit") : "3", 1, 20));
    dom_validate_metric(metric);
    vector<Color> ranked = colors;
    sort(ranked.begin(), ranked.end(), [&metric](const Color &left, const Color &right) {
        const int left_value = dom_metric_value(left, metric);
        const int right_value = dom_metric_value(right, metric);
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left.ident < right.ident;
    });
    vector<string> selected;
    const int take = min(limit, static_cast<int>(ranked.size()));
    for (int index = 0; index < take; ++index) {
        selected.push_back(ranked[static_cast<size_t>(index)].ident);
    }
    return "LEADERBOARD metric=" + metric + " top=" + met_render_ids(selected);
}

}  // namespace engine
