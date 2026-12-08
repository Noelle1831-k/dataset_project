#include "common.hpp"

namespace engine {

std::string formatTask(const Task &task) {
    std::string status =
        task.status() == TaskStatus::Scheduled ? "SCHEDULED" : "UNSCHEDULED";
    return "TASK id=" + task.id + " name=" + task.name +
           " prio=" + std::to_string(task.prio) +
           " dur=" + std::to_string(task.dur) +
           " deadline=" + std::to_string(task.deadline) +
           " status=" + status + " start=" + std::to_string(task.start) +
           " end=" + std::to_string(task.endTime());
}

std::string calculateReport(const std::vector<Task> &tasks, i64 windowBegin,
                            i64 windowEnd) {
    i64 count = static_cast<i64>(tasks.size());
    i64 scheduled = 0;
    i64 prioSum = 0;
    i64 durSum = 0;
    i64 planned = 0;
    std::vector<i64> priorities;
    priorities.reserve(tasks.size());
    for (const Task &task : tasks) {
        priorities.push_back(task.prio);
        prioSum += task.prio;
        durSum += task.dur;
        if (task.scheduled()) {
            ++scheduled;
            planned += task.dur;
        }
    }
    std::sort(priorities.begin(), priorities.end());
    i64 meanBp = count == 0 ? 0 : (prioSum * 10000) / count;
    i64 durMean = count == 0 ? 0 : durSum / count;
    i64 median = 0;
    i64 p90 = 0;
    if (count > 0) {
        i64 middle = count / 2;
        if (count % 2 == 1) {
            median = priorities[static_cast<size_t>(middle)];
        } else {
            median = (priorities[static_cast<size_t>(middle - 1)] +
                      priorities[static_cast<size_t>(middle)]) / 2;
        }
        i64 rank = (9 * count + 9) / 10;
        size_t index = static_cast<size_t>(std::max<i64>(0, rank - 1));
        p90 = priorities[index];
    }
    i64 span = windowEnd - windowBegin;
    i64 utilBp = span == 0 ? 0 : (planned * 10000) / span;
    return "REPORT count=" + std::to_string(count) +
           " scheduled=" + std::to_string(scheduled) +
           " unscheduled=" + std::to_string(count - scheduled) +
           " prio_mean_bp=" + std::to_string(meanBp) +
           " dur_mean=" + std::to_string(durMean) +
           " median_prio=" + std::to_string(median) +
           " p90_prio=" + std::to_string(p90) +
           " planned=" + std::to_string(planned) +
           " util_bp=" + std::to_string(utilBp);
}

std::vector<std::string> renderTasks(const std::vector<Task> &tasks) {
    if (tasks.empty()) {
        return {"NONE"};
    }
    std::vector<std::string> lines;
    lines.reserve(tasks.size());
    for (const Task &task : tasks) {
        lines.push_back(formatTask(task));
    }
    return lines;
}

std::vector<std::string> renderReport(const std::vector<Task> &tasks, i64 windowBegin,
                                      i64 windowEnd) {
    return {calculateReport(tasks, windowBegin, windowEnd)};
}

}  // namespace engine
