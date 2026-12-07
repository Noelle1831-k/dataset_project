#include "common.hpp"

using namespace std;

namespace engine {

i64 met_floor_mean(i64 total, i64 count) {
    if (count <= 0) return 0;
    return total / count;
}

i64 met_lower_median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    return values[static_cast<size_t>((static_cast<i64>(values.size()) - 1) / 2)];
}

Metrics met_compute(const Registry &registry, i64 history) {
    Metrics result;
    vector<i64> scores;
    vector<i64> hulls;
    result.pilots = static_cast<i64>(registry.pilots.size());
    result.sectors = static_cast<i64>(registry.sectors.size());
    result.active = srch_active_count(registry);
    result.cleared = srch_count_status(registry, SectorState::Cleared);
    i64 score_total = 0;
    i64 hull_total = 0;
    for (const auto &entry : registry.pilots) {
        const Pilot &pilot = entry.second;
        scores.push_back(pilot.score);
        hulls.push_back(pilot.hull);
        score_total += pilot.score;
        hull_total += pilot.hull;
        result.kills += pilot.kills;
    }
    result.mean_score = met_floor_mean(score_total, result.pilots);
    result.median_score = met_lower_median(scores);
    result.mean_hull = met_floor_mean(hull_total, result.pilots);
    result.power = srch_total_power(registry);
    result.history = history;
    return result;
}

string met_stats_line(const Metrics &metrics) {
    return "STATS pilots=" + to_string(metrics.pilots) +
           " active=" + to_string(metrics.active) +
           " sectors=" + to_string(metrics.sectors) +
           " cleared=" + to_string(metrics.cleared) +
           " kills=" + to_string(metrics.kills) +
           " mean_score=" + to_string(metrics.mean_score) +
           " median_score=" + to_string(metrics.median_score) +
           " mean_hull=" + to_string(metrics.mean_hull) +
           " power=" + to_string(metrics.power) +
           " history=" + to_string(metrics.history);
}

string met_rank_row(i64 place, const Pilot &pilot, const string &metric) {
    i64 value = 0;
    srch_metric_value(pilot, metric, value);
    return to_string(place) + " pilot=" + pilot.ident + " metric=" + metric +
           " value=" + to_string(value) +
           " score=" + to_string(pilot.score) +
           " kills=" + to_string(pilot.kills) +
           " hull=" + to_string(pilot.hull) +
           " status=" + pilot_state_text(pilot.status);
}

}  // namespace engine
