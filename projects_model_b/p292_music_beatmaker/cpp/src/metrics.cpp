#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::percentile_nearest(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    i64 index = (percent * static_cast<i64>(values.size()) + 99) / 100 - 1;
    index = max<i64>(0, min<i64>(index, static_cast<i64>(values.size()) - 1));
    return values[static_cast<size_t>(index)];
}

string engine::build_summary(const Registry& repo, const Config& config) {
    vector<const Pattern*> patterns = repo.all();
    Aggregate aggregate = repo.aggregate();
    i64 density_total = 0;
    vector<i64> hit_counts;
    for (const Pattern* pattern : patterns) {
        density_total += pattern->density();
        hit_counts.push_back(pattern->hits());
    }
    const i64 mean_density = patterns.empty()
        ? 0 : density_total / static_cast<i64>(patterns.size());
    return "SUMMARY patterns=" + to_string(aggregate.patterns) +
           " hits=" + to_string(aggregate.hits) +
           " mean_density=" + to_string(mean_density) +
           " median_hits=" + to_string(median(hit_counts)) +
           " p90_hits=" + to_string(percentile_nearest(hit_counts, 90)) +
           " mutations=" + to_string(aggregate.mutations) +
           " placements=" + to_string(aggregate.placements) +
           " bpm=" + to_string(config.bpm) + " swing=" + to_string(config.swing) +
           " quantize=" + to_string(config.quantize);
}

Lines engine::render_leaderboard(const vector<const Pattern*>& patterns,
                                 const string& metric, const Config& config) {
    if (patterns.empty()) return {"NONE"};
    Lines lines;
    for (size_t index = 0; index < patterns.size(); ++index) {
        const Pattern& pattern = *patterns[index];
        const i64 score = metric_score(pattern, metric, config).value();
        lines.push_back("RANK " + to_string(index + 1) + " id=" + pattern.ident +
                        " metric=" + metric + " score=" + to_string(score));
    }
    return lines;
}

string engine::render_inspection(const Pattern& pattern) {
    return pattern.inspect();
}
