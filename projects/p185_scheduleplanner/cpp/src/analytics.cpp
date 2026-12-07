#include "app.hpp"

#include <algorithm>

static const long long PER_MILLE = 1000;

long long mean_duration(const std::vector<Task> &tasks) {
    long long total = 0;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        total += tasks[i].dur;
    }
    if (tasks.empty()) {
        return 0;
    }
    return total / static_cast<long long>(tasks.size());
}

long long median_duration(const std::vector<Task> &tasks) {
    if (tasks.empty()) {
        return 0;
    }
    std::vector<long long> durations;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        durations.push_back(tasks[i].dur);
    }
    std::sort(durations.begin(), durations.end());
    std::size_t index = (durations.size() - 1) / 2;
    return durations[index];
}

long long planned_span(const std::vector<Task> &tasks, long long &minutes) {
    long long low = -1;
    long long high = -1;
    long long planned_minutes = 0;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        const Task &task = tasks[i];
        if (task.status == STATUS_PLANNED) {
            planned_minutes += task.dur;
            if (low < 0 || task.start < low) {
                low = task.start;
            }
            if (high < 0 || task.end > high) {
                high = task.end;
            }
        }
    }
    minutes = planned_minutes;
    if (low < 0 || high <= low) {
        return 0;
    }
    return high - low;
}

long long utilization(const std::vector<Task> &tasks) {
    long long minutes = 0;
    long long span = planned_span(tasks, minutes);
    if (span <= 0) {
        return 0;
    }
    return (minutes * PER_MILLE) / span;
}

std::string stats_line(const Store &state) {
    const std::vector<Task> &tasks = state.tasks;
    int pending = count_status(state, STATUS_PENDING);
    int planned = count_status(state, STATUS_PLANNED);
    int done = count_status(state, STATUS_DONE);
    long long total_dur = 0;
    for (std::size_t i = 0; i < tasks.size(); i += 1) {
        total_dur += tasks[i].dur;
    }
    long long minutes = 0;
    long long span = planned_span(tasks, minutes);
    std::string row = "STATS ";
    row += std::to_string(tasks.size());
    row += " ";
    row += std::to_string(pending);
    row += " ";
    row += std::to_string(planned);
    row += " ";
    row += std::to_string(done);
    row += " ";
    row += std::to_string(total_dur);
    row += " ";
    row += std::to_string(mean_duration(tasks));
    row += " ";
    row += std::to_string(median_duration(tasks));
    row += " ";
    row += std::to_string(span);
    row += " ";
    row += std::to_string(utilization(tasks));
    return row;
}
