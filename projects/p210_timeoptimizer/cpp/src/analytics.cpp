#include "app.hpp"

namespace analytics {

std::string render_stats(const Store &store) {
    std::size_t count = store.tasks.size();
    long long total = 0;
    long long dep_total = 0;
    int dur_max = 0;
    int dur_min = 0;
    int prio_max = 0;
    int deadline_min = 0;
    std::vector<int> durations;
    if (count == 0) {
        return "STATS count=0 total=0 mean=0 median=0 dur_max=0 dur_min=0 prio_max=0 deadline_min=0 deps=0";
    }
    dur_min = store.tasks[0].dur;
    deadline_min = store.tasks[0].deadline;
    for (std::size_t i = 0; i < count; i += 1) {
        const Task &task = store.tasks[i];
        total += task.dur;
        durations.push_back(task.dur);
        dep_total += static_cast<long long>(task.deps.size());
        if (task.dur > dur_max) {
            dur_max = task.dur;
        }
        if (task.dur < dur_min) {
            dur_min = task.dur;
        }
        if (task.prio > prio_max) {
            prio_max = task.prio;
        }
        if (task.deadline < deadline_min) {
            deadline_min = task.deadline;
        }
    }
    std::sort(durations.begin(), durations.end());
    long long mean = total / static_cast<long long>(count);
    std::size_t mid = count / 2;
    long long median = 0;
    if (count % 2 == 1) {
        median = durations[mid];
    } else {
        median = (static_cast<long long>(durations[mid - 1]) + durations[mid]) / 2;
    }
    return "STATS count=" + std::to_string(count) + " total=" + std::to_string(total) +
           " mean=" + std::to_string(mean) + " median=" + std::to_string(median) +
           " dur_max=" + std::to_string(dur_max) + " dur_min=" + std::to_string(dur_min) +
           " prio_max=" + std::to_string(prio_max) + " deadline_min=" + std::to_string(deadline_min) +
           " deps=" + std::to_string(dep_total);
}

std::vector<std::string> handle_stats(const Store &store, const std::vector<std::string> &raw) {
    std::vector<std::string> rows;
    if (raw.size() != 0) {
        rows.push_back("ERR SYNTAX");
        return rows;
    }
    rows.push_back(render_stats(store));
    return rows;
}

}
