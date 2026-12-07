#include "common.hpp"

using namespace std;

namespace engine {

i64 mean_of(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    i64 total = 0;
    for (size_t i = 0; i < values.size(); ++i) {
        total += values[i];
    }
    return total / static_cast<i64>(values.size());
}

i64 median_of(const vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t mid = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 percentile_of(const vector<i64> &values, i64 pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    const size_t index =
        static_cast<size_t>((pct * static_cast<i64>(ordered.size() - 1)) / 100);
    return ordered[index];
}

ScoreParts evaluate_score(const Registry &registry) {
    ScoreParts parts;
    parts.base = registry.stars * 120;
    parts.bonus = 0;
    if (registry.finished) {
        const i64 budget = (static_cast<i64>(registry.rows) +
                            static_cast<i64>(registry.cols)) * 4;
        parts.bonus = static_cast<i64>(registry.level) * 50 +
                      std::max<i64>(0, budget - registry.steps * 2);
    }
    parts.total = std::max<i64>(0, parts.base + parts.bonus - registry.steps * 3);
    return parts;
}

vector<string> render_state(const Registry &registry) {
    const ScoreParts score = evaluate_score(registry);
    return {"STATE level=" + to_string(registry.level) + " at=" +
            to_string(registry.row) + "," + to_string(registry.col) + " steps=" +
            to_string(registry.steps) + " stars=" + to_string(registry.stars) +
            "/" + to_string(registry.star_total) + " finished=" +
            to_string(registry.finished ? 1 : 0) + " score=" +
            to_string(score.total)};
}

vector<string> render_score(const Registry &registry) {
    const ScoreParts score = evaluate_score(registry);
    return {"SCORE level=" + to_string(registry.level) + " stars=" +
            to_string(registry.stars) + " steps=" + to_string(registry.steps) +
            " finished=" + to_string(registry.finished ? 1 : 0) + " base=" +
            to_string(score.base) + " bonus=" + to_string(score.bonus) +
            " total=" + to_string(score.total)};
}

vector<string> render_stats(const Registry &registry) {
    const vector<i64> &samples = registry.collected_distances;
    return {"STATS moves=" + to_string(registry.moves) + " collects=" +
            to_string(registry.collects) + " undos=" + to_string(registry.undos) +
            " stars=" + to_string(registry.stars) + " mean=" +
            to_string(mean_of(samples)) + " median=" +
            to_string(median_of(samples)) + " p95=" +
            to_string(percentile_of(samples, 95))};
}

}  // namespace engine
