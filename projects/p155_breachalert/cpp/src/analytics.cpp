#include "app.hpp"

#include <algorithm>

int median(std::vector<int> values) {
    std::sort(values.begin(), values.end());
    int n = static_cast<int>(values.size());
    if (n % 2 == 1) {
        return values[static_cast<std::size_t>(n / 2)];
    }
    int left = values[static_cast<std::size_t>(n / 2 - 1)];
    int right = values[static_cast<std::size_t>(n / 2)];
    return (left + right) / 2;
}

std::vector<std::string> cmdStats(const Store &store) {
    int n = store.count();
    if (n == 0) {
        return std::vector<std::string>{"OK 0 0 0 0 0 0 0 0"};
    }
    int total = 0;
    int maxRisk = 0;
    int openCount = 0;
    int triagedCount = 0;
    int closedCount = 0;
    std::vector<int> risks;
    for (const Item &item : store.items) {
        total += item.risk;
        risks.push_back(item.risk);
        if (item.risk > maxRisk) {
            maxRisk = item.risk;
        }
        if (item.state == "OPEN") {
            openCount += 1;
        } else if (item.state == "TRIAGED") {
            triagedCount += 1;
        } else if (item.state == "CLOSED") {
            closedCount += 1;
        }
    }
    int mean = total / n;
    int mid = median(risks);
    return std::vector<std::string>{
        "OK " + std::to_string(n) + " " + std::to_string(total) + " " +
        std::to_string(mean) + " " + std::to_string(mid) + " " +
        std::to_string(maxRisk) + " " + std::to_string(openCount) + " " +
        std::to_string(triagedCount) + " " + std::to_string(closedCount)
    };
}
