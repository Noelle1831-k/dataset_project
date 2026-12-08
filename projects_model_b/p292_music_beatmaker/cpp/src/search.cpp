#include "common.hpp"

using namespace std;
using namespace engine;

optional<i64> engine::metric_score(const Pattern& pattern, const string& metric,
                                   const Config& config) {
    if (metric == "hits") return pattern.hits();
    if (metric == "density") return pattern.density();
    if (metric == "velocity") return pattern.avg_velocity();
    if (metric == "energy") return pattern.energy(config);
    throw InputError("BAD_CHOICE", "invalid metric");
}

vector<const Pattern*> engine::rank_patterns(vector<const Pattern*> patterns,
                                             const string& metric, const Config& config) {
    sort(patterns.begin(), patterns.end(), [&](const Pattern* left, const Pattern* right) {
        i64 left_score = metric_score(*left, metric, config).value();
        i64 right_score = metric_score(*right, metric, config).value();
        if (left_score != right_score) return left_score > right_score;
        return left->ident < right->ident;
    });
    return patterns;
}

vector<const Pattern*> engine::select_top(vector<const Pattern*> patterns,
                                          const string& metric, i64 top,
                                          const Config& config) {
    vector<const Pattern*> ranked = rank_patterns(std::move(patterns), metric, config);
    if (static_cast<i64>(ranked.size()) > top) ranked.resize(static_cast<size_t>(top));
    return ranked;
}

vector<const Pattern*> engine::filter_patterns(const Registry& repo, const Fields& fields,
                                               const Config& config) {
    const string sound = as_choice_default(fields, "sound",
                                           {"all", "kick", "snare", "hat", "clap", "tom"},
                                           "all");
    auto low_value = as_int(fields, "min_hits", 0, 64, false);
    auto high_value = as_int(fields, "max_hits", 0, 64, false);
    const string order = as_choice_default(fields, "order",
                                           {"id", "hits", "density", "velocity", "energy"},
                                           "id");
    auto top = as_int(fields, "top", 1, 100, false);
    const i64 low = low_value ? *low_value : 0;
    const i64 high = high_value ? *high_value : 64;
    if (high < low) throw InputError("RANGE", "max_hits below min_hits");
    vector<const Pattern*> source = sound == "all" ? repo.all() : repo.sound(sound);
    vector<const Pattern*> selected;
    for (const Pattern* pattern : source) {
        if (low <= pattern->hits() && pattern->hits() <= high) selected.push_back(pattern);
    }
    if (order == "id") {
        sort(selected.begin(), selected.end(), [](const Pattern* left, const Pattern* right) {
            return left->ident < right->ident;
        });
    } else {
        selected = rank_patterns(selected, order, config);
    }
    if (top && static_cast<i64>(selected.size()) > *top) {
        selected.resize(static_cast<size_t>(*top));
    }
    return selected;
}

string engine::render_filter_row(const Pattern& pattern, const Config& config) {
    return "PATTERN id=" + pattern.ident + " sound=" + pattern.sound +
           " steps=" + to_string(pattern.steps) + " hits=" + to_string(pattern.hits()) +
           " density=" + to_string(pattern.density()) +
           " velocity=" + to_string(pattern.avg_velocity()) +
           " energy=" + to_string(pattern.energy(config));
}
