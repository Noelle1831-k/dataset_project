#include "app.hpp"

#include <algorithm>

namespace tp {

std::vector<std::string> cmdStats(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> out;
    if (!args.empty()) {
        out.push_back("ERR ARGS");
        return out;
    }
    std::vector<Leg> legs = allSorted(store);
    size_t count = legs.size();
    long long totalDist = 0;
    long long totalCost = 0;
    long long totalMins = 0;
    std::vector<long long> costs;
    const std::vector<std::string> &modes = allModes();
    std::vector<long long> modeCounts(modes.size(), 0);
    for (size_t i = 0; i < legs.size(); i += 1) {
        const Leg &leg = legs[i];
        totalDist += leg.dist;
        totalCost += leg.cost;
        totalMins += leg.mins;
        costs.push_back(leg.cost);
        for (size_t m = 0; m < modes.size(); m += 1) {
            if (leg.mode == modes[m]) {
                modeCounts[m] += 1;
            }
        }
    }

    long long median = 0;
    long long mean = 0;
    if (count > 0) {
        std::sort(costs.begin(), costs.end());
        size_t middle = count / 2;
        if (count % 2 == 1) {
            median = costs[middle];
        } else {
            median = (costs[middle - 1] + costs[middle]) / 2;
        }
        mean = totalMins / static_cast<long long>(count);
    }

    out.push_back("COUNT " + std::to_string(count));
    out.push_back("DIST " + std::to_string(totalDist));
    out.push_back("COST " + std::to_string(totalCost));
    out.push_back("MINS " + std::to_string(totalMins));
    out.push_back("MEDIAN_COST " + std::to_string(median));
    out.push_back("MEAN_MINS " + std::to_string(mean));
    for (size_t m = 0; m < modes.size(); m += 1) {
        out.push_back("MODE " + modes[m] + " " + std::to_string(modeCounts[m]));
    }
    out.push_back("OK STATS");
    return out;
}

}  // namespace tp
