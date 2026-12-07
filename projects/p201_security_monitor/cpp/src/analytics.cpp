#include "app.hpp"

#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace mon {

long long lowerMedian(std::vector<long long> &values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t index = (values.size() - 1) / 2;
    return values[index];
}

static void bumpBand(int &critical, int &high, int &medium, int &low, const std::string &band) {
    if (band == "CRITICAL") {
        critical += 1;
    } else if (band == "HIGH") {
        high += 1;
    } else if (band == "MEDIUM") {
        medium += 1;
    } else {
        low += 1;
    }
}

std::string statReport(Store &store) {
    std::vector<Flow> flows = storeAll(store);
    if (flows.empty()) {
        return "STAT 0 0 0 0 0 0 0 0 0";
    }
    long long total = 0;
    int maxScore = 0;
    int critical = 0;
    int high = 0;
    int medium = 0;
    int low = 0;
    std::vector<long long> sizes;
    for (size_t i = 0; i < flows.size(); ++i) {
        total += flows[i].bytes;
        sizes.push_back(flows[i].bytes);
        int score = riskScore(flows[i]);
        if (score > maxScore) {
            maxScore = score;
        }
        bumpBand(critical, high, medium, low, riskBand(score));
    }
    long long count = static_cast<long long>(flows.size());
    long long mean = total / count;
    long long median = lowerMedian(sizes);
    char buffer[256];
    std::snprintf(buffer, sizeof(buffer), "STAT %lld %lld %lld %lld %d %d %d %d %d", count, total, mean, median, maxScore,
                  critical, high, medium, low);
    return std::string(buffer);
}

}  // namespace mon
