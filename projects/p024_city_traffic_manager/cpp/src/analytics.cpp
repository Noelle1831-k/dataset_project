#include "app.hpp"

ll medianQueue(const City &city) {
    std::vector<ll> waiting;
    for (std::size_t index = 0; index < city.roads.size(); index += 1) {
        waiting.push_back(city.roads[index].queue);
    }
    if (waiting.empty()) {
        return 0;
    }
    std::sort(waiting.begin(), waiting.end());
    std::size_t middle = waiting.size() / 2;
    if (waiting.size() % 2 == 1) {
        return waiting[middle];
    }
    return floorDiv(waiting[middle - 1] + waiting[middle], 2);
}

std::string gradeFor(ll serviceBp) {
    if (serviceBp >= 9500) {
        return "A";
    } else if (serviceBp >= 8500) {
        return "B";
    } else if (serviceBp >= 7000) {
        return "C";
    } else if (serviceBp >= 5000) {
        return "D";
    }
    return "F";
}

ll serviceRatio(const City &city) {
    if (city.arrived == 0) {
        return 10000;
    }
    return floorDiv(city.moved * 10000, city.arrived);
}

std::vector<std::string> cmdStats(const City &city, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR ARG"};
    }
    ll queued = totalQueued(city);
    ll roads = static_cast<ll>(city.roads.size());
    ll mean = roads > 0 ? floorDiv(queued, roads) : 0;
    ll ratio = serviceRatio(city);
    std::string line = "STATS " + std::to_string(city.tick) + " " + std::to_string(roads);
    line += " " + std::to_string(city.arrived) + " " + std::to_string(city.moved);
    line += " " + std::to_string(city.delay) + " " + std::to_string(queued);
    line += " " + std::to_string(city.peak) + " " + std::to_string(mean);
    line += " " + std::to_string(medianQueue(city)) + " " + std::to_string(ratio);
    line += " " + gradeFor(ratio);
    return {line};
}
