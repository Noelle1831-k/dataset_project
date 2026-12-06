#include "app.hpp"

#include <algorithm>
#include <string>

namespace analytics {

Summary::Summary() : count(0), target(0), logged(0), pct(0), avgPriority(0), median(0) {}

int lowerMedian(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t index = (values.size() - 1) / 2;
    return values[index];
}

int completionPct(int target, int logged) {
    if (target <= 0) {
        return 0;
    }
    return (logged * 100) / target;
}

int averagePriority(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

Summary summarize(const Store &store) {
    Summary summary;
    summary.count = store.count();
    summary.target = store.targetTotal();
    summary.logged = store.loggedTotal();
    summary.pct = completionPct(summary.target, summary.logged);
    summary.avgPriority = averagePriority(store.priorityTotal(), summary.count);
    summary.median = lowerMedian(store.minutesHistogram());
    return summary;
}

std::string formatStats(const Summary &summary) {
    return "STATS " + std::to_string(summary.count) + " " + std::to_string(summary.target) + " " +
           std::to_string(summary.logged) + " " + std::to_string(summary.pct) + " " +
           std::to_string(summary.avgPriority) + " " + std::to_string(summary.median);
}

}
