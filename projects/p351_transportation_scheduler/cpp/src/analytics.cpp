#include "app.hpp"

std::vector<std::string> statsLines(const Store &store, const std::string &scope) {
    std::vector<std::string> lines;
    std::vector<Route> routes;
    std::vector<Route> all = storeOrdered(store);
    for (std::size_t i = 0; i < all.size(); i += 1) {
        if (scope == "ALL" || all[i].mode == scope) {
            routes.push_back(all[i]);
        }
    }
    int count = static_cast<int>(routes.size());
    long long totalDistance = 0;
    long long totalDuration = 0;
    long long totalCost = 0;
    int minDuration = 0;
    int maxDuration = 0;
    std::string fastestId = "-";
    int fastestEff = 0;
    std::string cheapestId = "-";
    int cheapestCost = 0;
    for (std::size_t i = 0; i < routes.size(); i += 1) {
        const Route &route = routes[i];
        totalDistance += route.distance;
        totalDuration += route.duration;
        totalCost += route.cost;
        int effective = effectiveTime(route);
        if (minDuration == 0 || route.duration < minDuration) {
            minDuration = route.duration;
        }
        if (route.duration > maxDuration) {
            maxDuration = route.duration;
        }
        if (fastestId == "-" || effective < fastestEff) {
            fastestId = route.id;
            fastestEff = effective;
        } else if (effective == fastestEff && route.id < fastestId) {
            fastestId = route.id;
            fastestEff = effective;
        }
        if (cheapestId == "-" || route.cost < cheapestCost) {
            cheapestId = route.id;
            cheapestCost = route.cost;
        } else if (route.cost == cheapestCost && route.id < cheapestId) {
            cheapestId = route.id;
            cheapestCost = route.cost;
        }
    }
    long long meanDuration = count > 0 ? totalDuration / count : 0;
    long long meanCost = count > 0 ? totalCost / count : 0;
    lines.push_back("STATS " + scope + " " + std::to_string(count));
    lines.push_back("TOTAL_DISTANCE " + std::to_string(totalDistance));
    lines.push_back("TOTAL_DURATION " + std::to_string(totalDuration));
    lines.push_back("TOTAL_COST " + std::to_string(totalCost));
    lines.push_back("MEAN_DURATION " + std::to_string(meanDuration));
    lines.push_back("MEAN_COST " + std::to_string(meanCost));
    lines.push_back("MIN_DURATION " + std::to_string(minDuration));
    lines.push_back("MAX_DURATION " + std::to_string(maxDuration));
    lines.push_back("FASTEST " + fastestId + " " + std::to_string(fastestEff));
    lines.push_back("CHEAPEST " + cheapestId + " " + std::to_string(cheapestCost));
    return lines;
}
