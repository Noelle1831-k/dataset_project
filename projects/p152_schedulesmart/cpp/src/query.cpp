#include "app.hpp"

int sumDurations(const std::vector<Task> &items) {
    int total = 0;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        total += items[i].dur;
    }
    return total;
}

std::vector<int> sortedDurations(const std::vector<Task> &items) {
    std::vector<int> values;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        values.push_back(items[i].dur);
    }
    std::sort(values.begin(), values.end());
    return values;
}

void priorityCounts(const std::vector<Task> &items, int counts[5]) {
    for (int level = 0; level < 5; level += 1) {
        counts[level] = 0;
    }
    for (std::size_t i = 0; i < items.size(); i += 1) {
        int level = items[i].prio;
        if (level < 1 || level > 5) {
            continue;
        }
        counts[level - 1] += 1;
    }
}

Tightest tightestSlack(const std::vector<Task> &items) {
    Tightest best;
    best.slack = 0;
    best.found = false;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        const Task &task = items[i];
        int slack = task.deadline * 480 - task.dur;
        if (!best.found || slack < best.slack) {
            best.id = task.id;
            best.slack = slack;
            best.found = true;
        } else if (slack == best.slack && task.id < best.id) {
            best.id = task.id;
        }
    }
    return best;
}

LoadInfo classifyLoad(const std::vector<Task> &items) {
    LoadInfo info;
    info.heavy = 0;
    info.urgent = 0;
    for (std::size_t i = 0; i < items.size(); i += 1) {
        const Task &task = items[i];
        if (task.dur >= 240) {
            info.heavy += 1;
        }
        if (task.prio >= 4) {
            info.urgent += 1;
        }
    }
    return info;
}

int nextFreeDay(const std::vector<int> &used, int deadline, int dur, int capacity) {
    int day = 1;
    while (day <= deadline) {
        if (used[day] + dur <= capacity) {
            return day;
        }
        day += 1;
    }
    return 0;
}
