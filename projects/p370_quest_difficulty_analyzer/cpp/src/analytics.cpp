#include "app.hpp"

#include <algorithm>
#include <iostream>

StatsReport summarize(Store &store) {
    std::vector<Quest> quests = store.active();
    std::vector<long long> difficulties;
    long long histogram[5] = {0, 0, 0, 0, 0};
    for (const Quest &quest : quests) {
        long long difficulty = computeDifficulty(quest);
        difficulties.push_back(difficulty);
        int index = gradeIndex(gradeOf(difficulty));
        if (index >= 0 && index < 5) {
            histogram[index] += 1;
        }
    }
    std::sort(difficulties.begin(), difficulties.end());
    StatsReport report;
    report.count = static_cast<long long>(difficulties.size());
    report.total = 0;
    for (long long value : difficulties) {
        report.total += value;
    }
    if (report.count > 0) {
        report.mean = report.total / report.count;
        report.median = difficulties[static_cast<std::size_t>((report.count - 1) / 2)];
        report.high = difficulties.back();
        report.low = difficulties.front();
    } else {
        report.mean = 0;
        report.median = 0;
        report.high = 0;
        report.low = 0;
    }
    for (int i = 0; i < 5; ++i) {
        report.histogram[i] = histogram[i];
    }
    return report;
}

void cmdStats(Store &store, const std::vector<std::string> &args) {
    if (!args.empty()) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    StatsReport report = summarize(store);
    std::cout << "STATS " << report.count << " " << report.total << " " << report.mean << " "
              << report.median << " " << report.high << " " << report.low << "\n";
    for (int i = 0; i < 5; ++i) {
        std::cout << "HIST " << GRADES[static_cast<std::size_t>(i)] << " " << report.histogram[i] << "\n";
    }
}
