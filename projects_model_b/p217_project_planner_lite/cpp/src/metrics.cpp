#include "common.hpp"

namespace engine {

ScoreStats met_scores(const std::vector<Task> &tasks) {
    ScoreStats stats;
    std::vector<i64> values;
    for (const Task &task : tasks) {
        values.push_back(dom_score(task));
    }
    std::sort(values.begin(), values.end());
    if (values.empty()) {
        return stats;
    }
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    stats.mean = dom_trunc_div(total, static_cast<i64>(values.size()));
    std::size_t mid = values.size() / 2;
    if (values.size() % 2 == 1) {
        stats.median = values[mid];
    } else {
        stats.median = dom_trunc_div(values[mid - 1] + values[mid], 2);
    }
    std::size_t idx = static_cast<std::size_t>((90 * (static_cast<i64>(values.size()) - 1)) / 100);
    stats.p90 = values[idx];
    stats.low = values.front();
    stats.high = values.back();
    return stats;
}

std::vector<std::string> met_report(const Registry &registry, i64 tick) {
    std::map<std::string, i64> counts = registry.counts();
    std::map<std::string, i64> effort = registry.effort();
    std::vector<Task> tasks = registry.tasks();
    ScoreStats stats = met_scores(tasks);
    i64 late = 0;
    for (const Task &task : tasks) {
        if (dom_is_late(task, tick)) {
            late += 1;
        }
    }
    std::vector<std::string> lines;
    lines.push_back("REPORT tick=" + std::to_string(tick) +
                    " total=" + std::to_string(registry.size()) +
                    " todo=" + std::to_string(counts["TODO"]) +
                    " doing=" + std::to_string(counts["DOING"]) +
                    " done=" + std::to_string(counts["DONE"]) +
                    " blocked=" + std::to_string(counts["BLOCKED"]));
    lines.push_back("EFFORT todo=" + std::to_string(effort["TODO"]) +
                    " doing=" + std::to_string(effort["DOING"]) +
                    " done=" + std::to_string(effort["DONE"]) +
                    " blocked=" + std::to_string(effort["BLOCKED"]));
    lines.push_back("SCORE mean=" + std::to_string(stats.mean) +
                    " median=" + std::to_string(stats.median) +
                    " p90=" + std::to_string(stats.p90) +
                    " max=" + std::to_string(stats.high) +
                    " min=" + std::to_string(stats.low));
    lines.push_back("LATE n=" + std::to_string(late));
    return lines;
}

}  // namespace engine
