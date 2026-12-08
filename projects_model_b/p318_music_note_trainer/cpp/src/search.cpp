#include "common.hpp"

namespace engine {

namespace {

bool in_mode(const Exercise& exercise, const std::string& mode) {
    if (mode == "ALL") {
        return true;
    }
    if (mode == "NOTE") {
        return exercise.mode == Mode::Note;
    }
    if (mode == "INTERVAL") {
        return exercise.mode == Mode::Interval;
    }
    return false;
}

}  // namespace

std::vector<Exercise> srch_filter(const Registry& registry, const std::string& mode,
                                  i64 min_level, i64 max_level) {
    std::vector<Exercise> hits;
    for (const auto& pair : registry.items) {
        const Exercise& exercise = pair.second;
        if (exercise.level < min_level || exercise.level > max_level) {
            continue;
        }
        if (!in_mode(exercise, mode)) {
            continue;
        }
        hits.push_back(exercise);
    }
    return hits;
}

i64 srch_metric_value(const Exercise& exercise, const std::string& by) {
    if (by == "STREAK") {
        return exercise.best_streak;
    }
    if (by == "ATTEMPTS") {
        return exercise.attempts;
    }
    return dom_accuracy_bp(exercise.correct, exercise.attempts);
}

std::vector<RankRow> srch_leaderboard(const Registry& registry, i64 k,
                                      const std::string& by) {
    std::vector<RankRow> rows;
    for (const auto& pair : registry.items) {
        const Exercise& exercise = pair.second;
        RankRow row;
        row.value = srch_metric_value(exercise, by);
        row.accuracy = dom_accuracy_bp(exercise.correct, exercise.attempts);
        row.attempts = exercise.attempts;
        row.eid = exercise.eid;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow& left, const RankRow& right) {
        if (left.value != right.value) {
            return left.value > right.value;
        }
        if (left.accuracy != right.accuracy) {
            return left.accuracy > right.accuracy;
        }
        if (left.attempts != right.attempts) {
            return left.attempts > right.attempts;
        }
        return left.eid < right.eid;
    });
    if (static_cast<std::size_t>(k) < rows.size()) {
        rows.resize(static_cast<std::size_t>(k));
    }
    return rows;
}

}  // namespace engine
