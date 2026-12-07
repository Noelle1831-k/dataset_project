#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::coverage_basis_points(size_t played, i64 cells) {
    if (cells <= 0) {
        return 0;
    }
    return static_cast<i64>(played) * 10000 / cells;
}

EvalResult engine::evaluate_state(const Engine &engine) {
    EvalResult result;
    result.score = engine.score;
    result.coverage_bp = coverage_basis_points(
        engine.registry.played_count(),
        static_cast<i64>(engine.rows) * engine.cols);
    if (engine.goal == 0) {
        result.progress_bp = 10000;
    } else if (engine.score <= 0) {
        result.progress_bp = 0;
    } else {
        result.progress_bp = min(static_cast<i64>(10000),
            engine.score * 10000 / engine.goal);
    }
    result.budget_used = engine.budget - engine.remaining;
    result.moves = engine.moves;
    result.goal_met = engine.score >= engine.goal ? 1 : 0;
    return result;
}

string engine::format_eval(const EvalResult &result) {
    return "OK EVAL score=" + to_string(result.score) +
        " coverage_bp=" + to_string(result.coverage_bp) +
        " progress_bp=" + to_string(result.progress_bp) +
        " budget_used=" + to_string(result.budget_used) +
        " moves=" + to_string(result.moves) +
        " goal_met=" + to_string(result.goal_met);
}

i64 engine::median_value(const vector<i64> &values) {
    const size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    const size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::percentile_value(const vector<i64> &values, int percentile) {
    const size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    const size_t rank = static_cast<size_t>(
        (static_cast<i64>(percentile) * static_cast<i64>(count) + 99) / 100);
    size_t index = rank == 0 ? 0 : rank - 1;
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

StatsResult engine::stats_state(const Engine &engine) {
    vector<i64> values;
    for (const Piece &piece : engine.registry.all()) {
        values.push_back(static_cast<i64>(piece.value));
    }
    sort(values.begin(), values.end());
    StatsResult result;
    result.pieces = values.size();
    result.staged = engine.registry.status_count(Status::Staged);
    result.played = engine.registry.status_count(Status::Played);
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    result.mean = values.empty() ? 0 : total / static_cast<i64>(values.size());
    result.median = median_value(values);
    result.p90 = percentile_value(values, 90);
    result.minimum = values.empty() ? 0 : values.front();
    result.maximum = values.empty() ? 0 : values.back();
    result.score = engine.score;
    result.coverage_bp = coverage_basis_points(
        engine.registry.played_count(),
        static_cast<i64>(engine.rows) * engine.cols);
    return result;
}

string engine::format_stats(const StatsResult &result) {
    return "OK STATS pieces=" + to_string(result.pieces) +
        " staged=" + to_string(result.staged) +
        " played=" + to_string(result.played) +
        " mean_value=" + to_string(result.mean) +
        " median_value=" + to_string(result.median) +
        " p90_value=" + to_string(result.p90) +
        " min_value=" + to_string(result.minimum) +
        " max_value=" + to_string(result.maximum) +
        " score=" + to_string(result.score) +
        " coverage_bp=" + to_string(result.coverage_bp);
}
