#include "app.hpp"

ll totalQueued(const City &city) {
    ll total = 0;
    for (std::size_t index = 0; index < city.roads.size(); index += 1) {
        total += city.roads[index].queue;
    }
    return total;
}

ll roadIndex(const City &city, const std::string &id) {
    for (std::size_t index = 0; index < city.roads.size(); index += 1) {
        if (city.roads[index].id == id) {
            return static_cast<ll>(index);
        }
    }
    return -1;
}

Road *findRoad(City &city, const std::string &id) {
    for (std::size_t index = 0; index < city.roads.size(); index += 1) {
        if (city.roads[index].id == id) {
            return &city.roads[index];
        }
    }
    return nullptr;
}

Signal *findSignal(City &city, const std::string &node) {
    for (std::size_t index = 0; index < city.signals.size(); index += 1) {
        if (city.signals[index].node == node) {
            return &city.signals[index];
        }
    }
    return nullptr;
}

ll recordPeak(City &city) {
    ll waiting = totalQueued(city);
    if (waiting > city.peak) {
        city.peak = waiting;
    }
    return waiting;
}
