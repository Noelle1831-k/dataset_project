#include "common.hpp"

using namespace std;
using namespace engine;

i64 metrics::median_duration(const vector<i64> &sorted_values) {
    i64 count = static_cast<i64>(sorted_values.size());
    if (count == 0) {
        return 0;
    }
    i64 middle = count / 2;
    if (count % 2 == 1) {
        return sorted_values[static_cast<size_t>(middle)];
    }
    i64 left = sorted_values[static_cast<size_t>(middle - 1)];
    i64 right = sorted_values[static_cast<size_t>(middle)];
    return (left + right) / 2;
}

i64 metrics::percentile_nearest_rank(const vector<i64> &sorted_values,
                                     i64 numerator, i64 denominator) {
    i64 count = static_cast<i64>(sorted_values.size());
    if (count == 0) {
        return 0;
    }
    i64 rank = (numerator * count + denominator - 1) / denominator;
    i64 index = std::max<i64>(0, rank - 1);
    return sorted_values[static_cast<size_t>(index)];
}

i64 metrics::count_conflicts(const vector<Task> &tasks) {
    i64 pairs = 0;
    i64 total = static_cast<i64>(tasks.size());
    for (i64 left = 0; left < total; ++left) {
        for (i64 right = left + 1; right < total; ++right) {
            if (tasks[static_cast<size_t>(left)].overlaps(tasks[static_cast<size_t>(right)])) {
                pairs += 1;
            }
        }
    }
    return pairs;
}

Metrics metrics::compute_metrics(const vector<Task> &tasks) {
    Metrics result;
    result.count = static_cast<i64>(tasks.size());
    vector<i64> values;
    for (const Task &task : tasks) {
        values.push_back(task.duration);
    }
    std::sort(values.begin(), values.end());
    i64 minutes = 0;
    for (i64 value : values) {
        minutes += value;
    }
    result.minutes = minutes;
    result.mean = result.count == 0 ? 0 : minutes / result.count;
    result.median = median_duration(values);
    result.p90 = percentile_nearest_rank(values, 9, 10);
    result.conflicts = count_conflicts(tasks);
    result.utilization = result.count == 0 ? 0 : std::min<i64>(
        10000, minutes * 10000 / DAY_MINUTES);
    Task top;
    if (search::best_task(tasks, top)) {
        result.top = to_string(top.task_id);
    }
    return result;
}

string metrics::render_report(const Registry &registry) {
    Metrics values = compute_metrics(registry.all());
    return "REPORT tasks=" + to_string(values.count) + " minutes=" +
           to_string(values.minutes) + " mean=" + to_string(values.mean) +
           " median=" + to_string(values.median) + " p90=" + to_string(values.p90) +
           " conflicts=" + to_string(values.conflicts) + " utilization_bps=" +
           to_string(values.utilization) + " top=" + values.top;
}
