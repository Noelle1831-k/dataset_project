#include "app.hpp"

std::string cmd_stats(Store &store, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARGS";
    }
    long long roads = 0;
    long long total_distance = 0;
    long long total_congestion = 0;
    int max_congestion = 0;
    long long accident_roads = 0;
    long long total_accidents = 0;
    for (const Road &road : store.roads) {
        if (!road.active) {
            continue;
        }
        roads += 1;
        total_distance += road.distance;
        total_congestion += road.congestion;
        total_accidents += road.accidents;
        if (road.congestion > max_congestion) {
            max_congestion = road.congestion;
        }
        if (road.accidents > 0) {
            accident_roads += 1;
        }
    }
    long long average = 0;
    if (roads > 0) {
        average = total_congestion * 10000 / roads;
    }
    return "STATS " + std::to_string(roads) + " " + std::to_string(total_distance) + " " +
           std::to_string(average) + " " + std::to_string(max_congestion) + " " +
           std::to_string(accident_roads) + " " + std::to_string(total_accidents);
}
