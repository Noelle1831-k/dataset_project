#include "app.hpp"
#include <algorithm>

namespace analytics {
int median_duration(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

int basis_points(int numerator, int denominator) {
    if (denominator <= 0) {
        return 0;
    }
    return (numerator * 10000) / denominator;
}

std::vector<std::string> stats_lines(const std::vector<Task> &tasks) {
    int total = static_cast<int>(tasks.size());
    int pending = 0;
    int scheduled = 0;
    int done = 0;
    int all_duration = 0;
    int workload = 0;
    int done_duration = 0;
    int priority_sum = 0;
    int late = 0;
    std::vector<int> durations;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        const Task &task = tasks[i];
        all_duration += task.duration;
        priority_sum += task.priority;
        durations.push_back(task.duration);
        if (task.status == 0) {
            pending += 1;
            workload += task.duration;
        } else if (task.status == 1) {
            scheduled += 1;
            workload += task.duration;
        } else {
            done += 1;
            done_duration += task.duration;
            if (task.finish > task.deadline) {
                late += 1;
            }
        }
    }
    int priority_bp = total > 0 ? (priority_sum * 1000) / total : 0;
    std::vector<std::string> lines;
    lines.push_back("TOTAL " + std::to_string(total));
    lines.push_back("PENDING " + std::to_string(pending));
    lines.push_back("SCHEDULED " + std::to_string(scheduled));
    lines.push_back("DONE " + std::to_string(done));
    lines.push_back("DURATION " + std::to_string(all_duration));
    lines.push_back("WORKLOAD " + std::to_string(workload));
    lines.push_back("LATE " + std::to_string(late));
    lines.push_back("MEDIAN_DURATION " + std::to_string(median_duration(durations)));
    lines.push_back("PRIORITY_BP " + std::to_string(priority_bp));
    lines.push_back("COMPLETION_BP " + std::to_string(basis_points(done, total)));
    lines.push_back("UTILIZATION_BP " + std::to_string(basis_points(done_duration, all_duration)));
    return lines;
}
}
