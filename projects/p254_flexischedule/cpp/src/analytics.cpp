#include "app.hpp"

Summary summarize(Store &store) {
    Summary data;
    data.active = store.size();
    data.total = 0;
    data.mean = 0;
    data.maxDur = 0;
    data.fixed = 0;
    data.prioSum = 0;
    for (int i = 0; i < (int)store.tasks.size(); i++) {
        const Task &task = store.tasks[i];
        data.total += task.dur;
        if (task.dur > data.maxDur) {
            data.maxDur = task.dur;
        }
        if (task.fixed == 1) {
            data.fixed += 1;
        }
        data.prioSum += task.prio;
    }
    if (data.active > 0) {
        data.mean = data.total / data.active;
    }
    return data;
}

std::string statsLine(Store &store) {
    Summary data = summarize(store);
    std::string line = "STATS " + std::to_string(data.active) + " " + std::to_string(data.total);
    line += " " + std::to_string(data.mean) + " " + std::to_string(data.maxDur);
    line += " " + std::to_string(data.fixed) + " " + std::to_string(data.prioSum);
    return line;
}

std::string histLine(Store &store, History &hist) {
    return "HIST " + std::to_string(hist.depth()) + " " + std::to_string(store.applied);
}

std::vector<std::string> renderStats(Store &store, const std::string &mode) {
    std::vector<std::string> lines;
    lines.push_back(statsLine(store));
    if (mode == "LOAD") {
        Summary data = summarize(store);
        int used = 0;
        if (store.work > 0) {
            long long scaled = (long long)data.total * 10000LL / (long long)store.work;
            used = (int)scaled;
        }
        lines.push_back("LOAD " + std::to_string(used));
    }
    return lines;
}
