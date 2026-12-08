#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 nearest_rank(const vector<i64> &values, i64 numerator, i64 denominator) {
    if (values.empty()) {
        return 0;
    }
    i64 rank = (static_cast<i64>(values.size()) * numerator + denominator - 1) / denominator;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > static_cast<i64>(values.size())) {
        rank = static_cast<i64>(values.size());
    }
    return values[static_cast<size_t>(rank - 1)];
}
}  // namespace

Metrics engine::compute_metrics(const vector<const Team *> &teams, i64 history) {
    Metrics metrics;
    metrics.history = history;
    if (teams.empty()) {
        return metrics;
    }
    vector<i64> scores;
    scores.reserve(teams.size());
    i64 total_score = 0;
    i64 total_ticks = 0;
    i64 total_updates = 0;
    for (const Team *team : teams) {
        scores.push_back(team->score);
        total_score += team->score;
        total_ticks += team->ticks;
        total_updates += team->updates;
    }
    sort(scores.begin(), scores.end());
    const i64 team_count = static_cast<i64>(teams.size());
    metrics.teams = teams.size();
    metrics.updates = total_updates;
    metrics.score_sum = total_score;
    metrics.score_mean = total_score / team_count;
    metrics.score_median = scores[static_cast<size_t>((team_count - 1) / 2)];
    metrics.score_p90 = nearest_rank(scores, 90, 100);
    for (i64 score : scores) {
        if (score > metrics.score_p90) {
            metrics.outliers += 1;
        }
    }
    metrics.ticks_sum = total_ticks;
    metrics.ticks_mean = total_ticks / team_count;
    metrics.spread = scores.back() - scores.front();
    return metrics;
}

string engine::render_report(const Metrics &metrics) {
    ostringstream output;
    output << "REPORT teams=" << metrics.teams
           << " updates=" << metrics.updates
           << " score_sum=" << metrics.score_sum
           << " score_mean=" << metrics.score_mean
           << " score_median=" << metrics.score_median
           << " score_p90=" << metrics.score_p90
           << " outliers=" << metrics.outliers
           << " ticks_sum=" << metrics.ticks_sum
           << " ticks_mean=" << metrics.ticks_mean
           << " spread=" << metrics.spread
           << " history=" << metrics.history;
    return output.str();
}
