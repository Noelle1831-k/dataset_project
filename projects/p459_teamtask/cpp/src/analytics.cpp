#include "app.hpp"

struct Stats {
    int tasks;
    int members;
    int open_count;
    int done_count;
    int estimate_sum;
    int logged_sum;
    int average;
    int overdue;
};

Stats summarize(Store &store) {
    Stats info;
    info.tasks = static_cast<int>(store.tasks.size());
    info.members = static_cast<int>(store.members.size());
    info.open_count = 0;
    info.done_count = 0;
    info.estimate_sum = 0;
    info.logged_sum = 0;
    info.average = 0;
    info.overdue = 0;
    int progress_sum = 0;
    for (std::map<std::string, Task>::iterator it = store.tasks.begin(); it != store.tasks.end(); ++it) {
        Task &task = it->second;
        if (task.status == "DONE") {
            info.done_count += 1;
        } else {
            info.open_count += 1;
            if (task.deadline < store.now) {
                info.overdue += 1;
            }
        }
        info.estimate_sum += task.estimate;
        info.logged_sum += task.logged;
        progress_sum += progress_of(task);
    }
    if (info.tasks > 0) {
        info.average = progress_sum / info.tasks;
    }
    return info;
}

std::string format_stats(const Stats &info) {
    std::string line = "STATS tasks=" + std::to_string(info.tasks);
    line += " members=" + std::to_string(info.members);
    line += " open=" + std::to_string(info.open_count);
    line += " done=" + std::to_string(info.done_count);
    line += " est=" + std::to_string(info.estimate_sum);
    line += " logged=" + std::to_string(info.logged_sum);
    line += " avg_progress=" + std::to_string(info.average);
    line += " overdue=" + std::to_string(info.overdue);
    return line;
}

std::string cmd_stats(Store &store, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARG";
    }
    Stats info = summarize(store);
    return format_stats(info);
}
