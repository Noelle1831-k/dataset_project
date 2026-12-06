#include "app.hpp"

#include <cstddef>
#include <map>
#include <string>
#include <vector>

static int rating(const Store &store, const Counts &counts) {
    if (counts.total == 0) {
        return 0;
    }
    long long weight_total = 0;
    long long weight_done = 0;
    for (std::size_t index = 0; index < store.task_order.size(); index += 1) {
        std::map<std::string, Task>::const_iterator it = store.tasks.find(store.task_order[index]);
        if (it == store.tasks.end()) {
            continue;
        }
        const Task &task = it->second;
        long long weight = static_cast<long long>(task.priority) * task.duration;
        weight_total += weight;
        if (task.status == "DONE") {
            weight_done += weight;
        }
    }
    long long ratio = (static_cast<long long>(counts.done) * 100) / counts.total;
    long long weighted = 0;
    if (weight_total > 0) {
        weighted = (weight_done * 100) / weight_total;
    }
    long long score = (ratio + weighted) / 2;
    if (score < 0) {
        return 0;
    }
    if (score > 100) {
        return 100;
    }
    return static_cast<int>(score);
}

std::string stats_report(const Store &store, std::vector<std::string> &lines) {
    Counts counts = store.counts();
    int score = rating(store, counts);
    std::string line = "STATS budget=" + std::to_string(store.budget) +
                       " spent=" + std::to_string(store.spent) +
                       " day=" + std::to_string(store.day) +
                       " tasks=" + std::to_string(counts.total) +
                       " done=" + std::to_string(counts.done) +
                       " active=" + std::to_string(counts.active) +
                       " pending=" + std::to_string(counts.pending) +
                       " blocked=" + std::to_string(counts.blocked) +
                       " members=" + std::to_string(store.member_order.size()) +
                       " rating=" + std::to_string(score);
    lines.push_back(line);
    return "";
}
