#include "common.hpp"

namespace engine {

Stats aggregate(const std::vector<Task> &tasks) {
    Stats stats;
    stats.count = tasks.size();
    stats.total = 0;
    stats.mean = 0;
    stats.median = 0;
    stats.p90 = 0;
    stats.overdue = 0;
    for (i64 i = 0; i < 4; ++i) {
        stats.bands[i] = 0;
    }
    std::vector<i64> durations;
    for (const auto &task : tasks) {
        durations.push_back(task.dur);
        stats.total += task.dur;
        if (task.due == 0) {
            stats.overdue += 1;
        }
    }
    if (tasks.empty()) {
        return stats;
    }
    std::sort(durations.begin(), durations.end());
    stats.mean = stats.total / static_cast<i64>(stats.count);
    const std::size_t middle = durations.size() / 2;
    if (durations.size() % 2 == 1) {
        stats.median = durations[middle];
    } else {
        stats.median = (durations[middle - 1] + durations[middle]) / 2;
    }
    i64 index = (9 * static_cast<i64>(durations.size()) + 9) / 10 - 1;
    index = std::max(static_cast<i64>(0), std::min(index,
                    static_cast<i64>(durations.size()) - 1));
    stats.p90 = durations[static_cast<std::size_t>(index)];
    countBands(tasks, stats.bands);
    return stats;
}

void reportLines(const std::vector<Task> &tasks, std::vector<std::string> *out) {
    const Stats stats = aggregate(tasks);
    out->push_back("REPORT count=" + std::to_string(stats.count)
                   + " total=" + std::to_string(stats.total)
                   + " mean=" + std::to_string(stats.mean)
                   + " median=" + std::to_string(stats.median)
                   + " p90=" + std::to_string(stats.p90)
                   + " overdue=" + std::to_string(stats.overdue)
                   + " bands=" + std::to_string(stats.bands[0]) + "/"
                   + std::to_string(stats.bands[1]) + "/"
                   + std::to_string(stats.bands[2]) + "/"
                   + std::to_string(stats.bands[3]));
    const std::vector<Task> leaders = topK(tasks, 3);
    for (const auto &task : leaders) {
        out->push_back("TOP " + task.tid + " score=" + std::to_string(task.score()));
    }
    out->push_back("END count=" + std::to_string(stats.count));
}

std::string renderError(const std::string &code, const std::string &detail) {
    if (detail.empty()) {
        return "ERR " + code;
    }
    return "ERR " + code + " " + detail;
}

}  // namespace engine
