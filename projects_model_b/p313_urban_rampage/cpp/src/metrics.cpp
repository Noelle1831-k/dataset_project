#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
constexpr i64 OUTLIER_MARGIN = 15;
}

vector<i64> engine::score_list(const vector<Vigilante>& roster) {
    vector<i64> values;
    values.reserve(roster.size());
    for (const Vigilante& vig : roster) {
        values.push_back(vig.score);
    }
    return values;
}

i64 engine::mean_score(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 engine::median_score(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t n = ordered.size();
    if (n % 2 == 1) {
        return ordered[n / 2];
    }
    return ordered[(n - 1) / 2];
}

i64 engine::percentile(const vector<i64>& values, i64 numerator, i64 denominator) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t idx = static_cast<size_t>((static_cast<i64>(ordered.size()) * numerator) / denominator);
    if (idx >= ordered.size()) {
        idx = ordered.size() - 1;
    }
    return ordered[idx];
}

i64 engine::outlier_count(const vector<i64>& values) {
    if (values.empty()) {
        return 0;
    }
    i64 limit = mean_score(values) + OUTLIER_MARGIN;
    i64 count = 0;
    for (i64 value : values) {
        if (value > limit) {
            ++count;
        }
    }
    return count;
}

vector<string> engine::render_rollup(const Registry& registry) {
    vector<i64> values = score_list(registry.all());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    const Campaign& camp = registry.campaign();
    return {"OK REPORT vigilantes=" + to_string(static_cast<i64>(registry.count())) + " score=" +
            to_string(total) + " captures=" + to_string(registry.total_captures()) + " heat=" +
            to_string(registry.total_heat()) + " budget=" + to_string(camp.budget) + " mean=" +
            to_string(mean_score(values)) + " median=" + to_string(median_score(values)) + " p90=" +
            to_string(percentile(values, 9, 10)) + " outliers=" + to_string(outlier_count(values))};
}

vector<string> engine::render_individual(const Vigilante& vig) {
    return {"OK REPORT id=" + vig.vid + " skill=" + to_string(vig.skill) + " stealth=" +
            to_string(vig.stealth) + " weapon=" + to_string(vig.weapon) + " score=" +
            to_string(vig.score) + " captures=" + to_string(vig.captures) + " heat=" +
            to_string(vig.heat) + " deployments=" + to_string(vig.deployments) + " status=" +
            status_of(vig)};
}
