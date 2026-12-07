#include "app.hpp"

namespace analytics {

vector<long long> totals(const Registry &reg) {
    long long allow = 0;
    long long block = 0;
    long long hits = 0;
    long long denied = 0;
    long long nbytes = 0;
    const vector<Port> &items = store::allPorts(reg);
    for (size_t index = 0; index < items.size(); index += 1) {
        const Port &item = items[index];
        if (item.action == "ALLOW") {
            allow += 1;
        } else {
            block += 1;
        }
        hits += item.hits;
        denied += item.denied;
        nbytes += item.bytes;
    }
    return {allow, block, hits, denied, nbytes};
}

long long meanScore(const Registry &reg) {
    const vector<Port> &items = store::allPorts(reg);
    if (items.empty()) {
        return 0;
    }
    long long total = 0;
    for (size_t index = 0; index < items.size(); index += 1) {
        total += items[index].score;
    }
    return total / static_cast<long long>(items.size());
}

long long medianScore(const Registry &reg) {
    vector<long long> scores;
    const vector<Port> &items = store::allPorts(reg);
    for (size_t index = 0; index < items.size(); index += 1) {
        scores.push_back(items[index].score);
    }
    std::sort(scores.begin(), scores.end());
    size_t size = scores.size();
    if (size == 0) {
        return 0;
    }
    size_t mid = size / 2;
    if (size % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

size_t outlierCount(const Registry &reg, long long mean) {
    size_t count = 0;
    const vector<Port> &items = store::allPorts(reg);
    for (size_t index = 0; index < items.size(); index += 1) {
        long long diff = items[index].score - mean;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff * limits::OUTLIER_SLOPE > mean * limits::OUTLIER_BASE) {
            count += 1;
        }
    }
    return count;
}

vector<string> stats(const Registry &reg) {
    vector<long long> sums = totals(reg);
    long long mean = meanScore(reg);
    long long median = medianScore(reg);
    size_t outliers = outlierCount(reg, mean);
    size_t ports = store::countPorts(reg);
    string line = "STATS " + std::to_string(ports) + " " + std::to_string(sums[0]) +
                  " " + std::to_string(sums[1]) + " " + std::to_string(sums[2]) +
                  " " + std::to_string(sums[3]) + " " + std::to_string(sums[4]) +
                  " " + std::to_string(mean) + " " + std::to_string(median) + " " +
                  std::to_string(outliers);
    return {line};
}

}  // namespace analytics
