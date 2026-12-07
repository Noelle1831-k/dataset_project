#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::lower_median(const std::vector<i64> &values) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    size_t size = ordered.size();
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

i64 engine::nearest_rank(const std::vector<i64> &values, i64 pct) {
    if (values.empty()) {
        return 0;
    }
    vector<i64> ordered = values;
    std::sort(ordered.begin(), ordered.end());
    i64 size = static_cast<i64>(ordered.size());
    i64 rank = (pct * size + 99) / 100;
    i64 index = rank - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= size) {
        index = size - 1;
    }
    return ordered[static_cast<size_t>(index)];
}

ReportStats engine::build_report(const std::vector<Task> &tasks, const std::string &scope, i64 day_count) {
    ReportStats stats;
    stats.scope = scope;
    stats.count = static_cast<i64>(tasks.size());
    vector<i64> durations;
    i64 done_minutes = 0;
    for (const Task &task : tasks) {
        stats.minutes += task.dur;
        durations.push_back(task.dur);
        if (task.state == TaskState::Done) {
            ++stats.done;
            done_minutes += task.dur;
        } else if (task.state == TaskState::Pending) {
            ++stats.pending;
        } else {
            ++stats.skipped;
        }
    }
    i64 capacity = day_count > 0 ? kCapacityPerDay * day_count : kCapacityPerDay;
    stats.util = stats.count > 0 ? (done_minutes * 10000) / capacity : 0;
    stats.eff = stats.count > 0 ? (stats.done * 10000) / stats.count : 0;
    stats.median = lower_median(durations);
    stats.p90 = nearest_rank(durations, 90);
    return stats;
}

std::string engine::render_report(const ReportStats &stats) {
    return string("OK REPORT scope=") + stats.scope + " count=" + to_string(stats.count)
        + " minutes=" + to_string(stats.minutes) + " done=" + to_string(stats.done)
        + " pending=" + to_string(stats.pending) + " skipped=" + to_string(stats.skipped)
        + " util=" + to_string(stats.util) + " median=" + to_string(stats.median)
        + " p90=" + to_string(stats.p90) + " eff=" + to_string(stats.eff);
}
