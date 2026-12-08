#include "common.hpp"

namespace engine {

i64 met_mean(const std::vector<i64>& samples) {
    if (samples.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : samples) {
        total += value;
    }
    return total / static_cast<i64>(samples.size());
}

i64 met_median(const std::vector<i64>& samples) {
    if (samples.empty()) {
        return 0;
    }
    std::vector<i64> ordered = samples;
    std::sort(ordered.begin(), ordered.end());
    std::size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) {
        return ordered[middle];
    }
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 met_p90(const std::vector<i64>& samples) {
    if (samples.empty()) {
        return 0;
    }
    std::vector<i64> ordered = samples;
    std::sort(ordered.begin(), ordered.end());
    i64 size = static_cast<i64>(ordered.size());
    i64 index = (9 * size + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= size) {
        index = size - 1;
    }
    return ordered[static_cast<std::size_t>(index)];
}

std::string met_inspect_line(const Exercise& exercise) {
    std::ostringstream line;
    line << "OK INSPECT eid=" << exercise.eid << " mode=" << dom_mode_label(exercise.mode)
         << " level=" << exercise.level << " seed=" << exercise.seed
         << " attempts=" << exercise.attempts << " correct=" << exercise.correct
         << " accuracy_bp=" << dom_accuracy_bp(exercise.correct, exercise.attempts)
         << " streak=" << exercise.streak << " best_streak=" << exercise.best_streak
         << " latency_total=" << exercise.latency_total
         << " level_ups=" << exercise.level_ups << " status=ACTIVE";
    return line.str();
}

std::string met_item_line(const Exercise& exercise) {
    std::ostringstream line;
    line << "ITEM eid=" << exercise.eid << " mode=" << dom_mode_label(exercise.mode)
         << " level=" << exercise.level << " attempts=" << exercise.attempts
         << " accuracy_bp=" << dom_accuracy_bp(exercise.correct, exercise.attempts);
    return line.str();
}

std::string met_rank_line(i64 position, const RankRow& row) {
    std::ostringstream line;
    line << "RANK pos=" << position << " eid=" << row.eid << " value=" << row.value
         << " accuracy_bp=" << row.accuracy << " attempts=" << row.attempts;
    return line.str();
}

std::string met_report_line(const Registry& registry) {
    std::vector<i64> samples = registry.latencies;
    i64 attempts = reg_total_attempts(registry);
    i64 correct = reg_total_correct(registry);
    std::ostringstream line;
    line << "OK REPORT exercises=" << static_cast<i64>(reg_count(registry))
         << " attempts=" << attempts << " correct=" << correct
         << " accuracy_bp=" << dom_accuracy_bp(correct, attempts)
         << " mean_latency=" << met_mean(samples)
         << " median_latency=" << met_median(samples)
         << " p90_latency=" << met_p90(samples);
    return line.str();
}

}  // namespace engine
