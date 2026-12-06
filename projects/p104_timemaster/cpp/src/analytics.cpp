#include "app.hpp"

#include <algorithm>

std::vector<int> durationStats(const std::vector<Task> &tasks) {
    std::vector<int> durations;
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        durations.push_back(tasks[i].duration);
    }
    std::sort(durations.begin(), durations.end());
    return durations;
}

int medianOf(const std::vector<int> &durations) {
    int n = static_cast<int>(durations.size());
    if (n == 0) {
        return 0;
    }
    if (n % 2 == 1) {
        return durations[n / 2];
    }
    int left = durations[n / 2 - 1];
    int right = durations[n / 2];
    return (left + right) / 2;
}

void busiestSlot(const std::vector<Task> &tasks, int &bestSlot, int &bestFreq) {
    std::vector<int> slots;
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        slots.push_back(tasks[i].slot);
    }
    std::sort(slots.begin(), slots.end());
    bestSlot = -1;
    bestFreq = 0;
    int index = 0;
    while (index < static_cast<int>(slots.size())) {
        int slot = slots[index];
        int run = 0;
        while (index < static_cast<int>(slots.size()) && slots[index] == slot) {
            run += 1;
            index += 1;
        }
        if (run > bestFreq) {
            bestFreq = run;
            bestSlot = slot;
        }
    }
}

std::vector<int> priorityHistogram(const std::vector<Task> &tasks) {
    std::vector<int> counts(5, 0);
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        int level = tasks[i].priority;
        if (level >= 1 && level <= 5) {
            counts[level - 1] += 1;
        }
    }
    return counts;
}

std::vector<std::string> statsLines(Store &db) {
    std::vector<Task> tasks = allTasks(db);
    int total = 0;
    for (std::size_t i = 0; i < tasks.size(); ++i) {
        total += tasks[i].duration;
    }
    std::vector<std::string> lines;
    lines.push_back("STATS " + std::to_string(tasks.size()));
    lines.push_back("TOTAL " + std::to_string(total));
    int mean = 0;
    if (!tasks.empty()) {
        mean = total / static_cast<int>(tasks.size());
    }
    lines.push_back("MEAN " + std::to_string(mean));
    std::vector<int> durations = durationStats(tasks);
    lines.push_back("MEDIAN " + std::to_string(medianOf(durations)));
    int spread = 0;
    if (!durations.empty()) {
        spread = durations[durations.size() - 1] - durations[0];
    }
    lines.push_back("SPREAD " + std::to_string(spread));
    int slot = -1;
    int freq = 0;
    busiestSlot(tasks, slot, freq);
    lines.push_back("BUSIEST " + std::to_string(slot) + " " + std::to_string(freq));
    lines.push_back("OVERLAP " + std::to_string(overlapPairs(db)));
    lines.push_back("LOAD " + std::to_string(total * 10000 / DAY_MINUTES));
    std::vector<int> counts = priorityHistogram(tasks);
    std::string histogram = "PRIORITY";
    for (std::size_t i = 0; i < counts.size(); ++i) {
        histogram += " " + std::to_string(counts[i]);
    }
    lines.push_back(histogram);
    return lines;
}
