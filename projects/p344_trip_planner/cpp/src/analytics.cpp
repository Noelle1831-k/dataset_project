#include "app.hpp"
#include <algorithm>

std::vector<std::string> statsReport(const TripStore &store) {
    std::vector<Route> routes = sortedRoutes(store);
    std::size_t count = routes.size();
    if (count == 0) {
        return {"STATS 0 0 0 0 0 0"};
    }
    long long totalDistance = 0;
    long long totalMinutes = 0;
    long long totalCost = 0;
    long long maxTraffic = 0;
    std::vector<long long> minutes;
    minutes.reserve(count);
    for (std::size_t i = 0; i < routes.size(); i += 1) {
        totalDistance += routes[i].distance;
        totalMinutes += routes[i].minutes;
        totalCost += routes[i].cost;
        if (routes[i].traffic > maxTraffic) {
            maxTraffic = routes[i].traffic;
        }
        minutes.push_back(routes[i].minutes);
    }
    long long mean = totalMinutes / static_cast<long long>(count);
    std::sort(minutes.begin(), minutes.end());
    std::size_t medianIndex = (count - 1) / 2;
    long long median = minutes[medianIndex];
    return {"STATS " + std::to_string(count) + " " +
            std::to_string(totalDistance) + " " + std::to_string(mean) + " " +
            std::to_string(median) + " " + std::to_string(totalCost) + " " +
            std::to_string(maxTraffic)};
}
