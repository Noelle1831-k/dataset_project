#include "app.hpp"

#include <algorithm>
#include <sstream>

namespace analytics {

static int medianCost(std::vector<int> costs) {
    if (costs.empty()) {
        return 0;
    }
    std::sort(costs.begin(), costs.end());
    size_t index = (costs.size() - 1) / 2;
    return costs[index];
}

static int outlierCount(const std::vector<int> &costs, int mean) {
    if (costs.empty()) {
        return 0;
    }
    int limit = mean * 2;
    int count = 0;
    for (size_t i = 0; i < costs.size(); i += 1) {
        if (costs[i] > limit) {
            count += 1;
        }
    }
    return count;
}

StatLine summarize(const State &state) {
    StatLine stats;
    stats.docs = static_cast<int>(state.docs.size());
    stats.blocks = 0;
    stats.units = 0;
    for (size_t i = 0; i < state.docs.size(); i += 1) {
        stats.blocks += static_cast<int>(state.docs[i].blocks.size());
        stats.units += store::docCost(state.docs[i]);
    }
    std::vector<int> costs = query::blockCosts(state);
    stats.mean = 0;
    if (stats.docs > 0) {
        stats.mean = stats.units / stats.docs;
    }
    int blockMean = 0;
    if (stats.blocks > 0) {
        blockMean = stats.units / stats.blocks;
    }
    stats.median = medianCost(costs);
    stats.outliers = outlierCount(costs, blockMean);
    return stats;
}

std::string formatStats(const StatLine &stats) {
    std::ostringstream out;
    out << "STATS docs=" << stats.docs << " blocks=" << stats.blocks
        << " units=" << stats.units << " mean=" << stats.mean
        << " median=" << stats.median << " outliers=" << stats.outliers;
    return out.str();
}

}
