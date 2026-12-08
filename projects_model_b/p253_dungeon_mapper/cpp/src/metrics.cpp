#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int kind_index(const string &kind) {
    if (kind == "room") {
        return 0;
    }
    if (kind == "corridor") {
        return 1;
    }
    if (kind == "trap") {
        return 2;
    }
    return 3;
}
}  // namespace

namespace engine {

i64 median_value(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 nearest_rank_p90(vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const i64 count = static_cast<i64>(values.size());
    i64 index = (9 * count - 1) / 10;
    if (index >= count) {
        index = count - 1;
    }
    return values[static_cast<size_t>(index)];
}

ReportStats summarize(const Registry &registry) {
    ReportStats stats;
    vector<i64> scores;
    i64 score_total = 0;
    i64 value_total = 0;
    i64 risk_total = 0;
    for (const string &tile_id : registry.all_ids()) {
        const Tile *tile = registry.find(tile_id);
        const int links = registry.degree(tile_id);
        const i64 score = tile_score(*tile, links);
        scores.push_back(score);
        score_total += score;
        value_total += tile->value;
        risk_total += tile->risk;
        if (tile->risk >= 60) {
            ++stats.high_risk;
        }
        if (links == 0) {
            ++stats.isolated;
        }
        ++stats.kind_counts[kind_index(tile->kind)];
    }
    stats.count = static_cast<int>(scores.size());
    stats.used = registry.used;
    stats.links = static_cast<int>(registry.links.size());
    stats.value_total = static_cast<int>(value_total);
    if (stats.count > 0) {
        stats.risk_average = static_cast<int>(risk_total / stats.count);
        stats.mean = static_cast<int>(score_total / stats.count);
    }
    stats.median = static_cast<int>(median_value(scores));
    stats.p90 = static_cast<int>(nearest_rank_p90(scores));
    return stats;
}

vector<string> render_report(const Registry &registry) {
    const ReportStats stats = summarize(registry);
    vector<string> lines;
    lines.push_back("REPORT cells=" + to_string(stats.count) +
                    " budget_used=" + to_string(stats.used) +
                    " links=" + to_string(stats.links));
    lines.push_back("REPORT value_total=" + to_string(stats.value_total) +
                    " risk_avg=" + to_string(stats.risk_average));
    lines.push_back("REPORT score_mean=" + to_string(stats.mean) +
                    " score_median=" + to_string(stats.median) +
                    " score_p90=" + to_string(stats.p90));
    lines.push_back("REPORT high_risk=" + to_string(stats.high_risk) +
                    " isolated=" + to_string(stats.isolated));
    lines.push_back("REPORT kind room=" + to_string(stats.kind_counts[0]) +
                    " corridor=" + to_string(stats.kind_counts[1]) +
                    " trap=" + to_string(stats.kind_counts[2]) +
                    " treasure=" + to_string(stats.kind_counts[3]));
    return lines;
}

}  // namespace engine
