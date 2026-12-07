#include "common.hpp"

namespace engine {

Metrics evaluate_metrics(const std::vector<Task> &tasks) {
    Metrics data;
    data.count = static_cast<i64>(tasks.size());
    if (tasks.empty()) {
        return data;
    }
    std::vector<i64> efforts;
    for (const Task &task : tasks) {
        efforts.push_back(task.effort);
    }
    std::sort(efforts.begin(), efforts.end());
    for (i64 effort : efforts) {
        data.total_effort += effort;
    }
    i64 middle = data.count / 2;
    data.median_effort = efforts[static_cast<std::size_t>(middle)];
    if (data.count % 2 == 0) {
        data.median_effort = (efforts[static_cast<std::size_t>(middle - 1)] +
                             data.median_effort) / 2;
    }
    i64 index = std::min<i64>(data.count - 1, (9 * data.count) / 10);
    data.p90_effort = efforts[static_cast<std::size_t>(index)];
    for (const Task &task : tasks) {
        if (task.deadline <= 7) {
            ++data.urgent;
        }
    }
    data.mean_effort = data.total_effort / data.count;
    std::map<std::string, i64> categories;
    for (const Task &task : tasks) {
        ++categories[task.category];
    }
    for (const auto &entry : categories) {
        if (data.top_category == "none" ||
            entry.second > categories[data.top_category] ||
            (entry.second == categories[data.top_category] &&
             entry.first < data.top_category)) {
            data.top_category = entry.first;
        }
    }
    return data;
}

std::string task_line(const Task &task) {
    return "TASK id=" + task.task_id + " priority=" + std::to_string(task.priority) +
           " effort=" + std::to_string(task.effort) + " deadline=" +
           std::to_string(task.deadline) + " category=" + task.category +
           " score=" + std::to_string(task_score(task));
}

std::string rank_line(i64 position, const Task &task) {
    return "RANK " + std::to_string(position) + " id=" + task.task_id +
           " score=" + std::to_string(task_score(task)) +
           " priority=" + std::to_string(task.priority) +
           " deadline=" + std::to_string(task.deadline);
}

std::string report_line(const std::vector<Task> &tasks) {
    Metrics data = evaluate_metrics(tasks);
    return "REPORT count=" + std::to_string(data.count) +
           " total_effort=" + std::to_string(data.total_effort) +
           " mean_effort=" + std::to_string(data.mean_effort) +
           " median_effort=" + std::to_string(data.median_effort) +
           " p90_effort=" + std::to_string(data.p90_effort) +
           " urgent=" + std::to_string(data.urgent) +
           " top_category=" + data.top_category;
}

} // namespace engine
