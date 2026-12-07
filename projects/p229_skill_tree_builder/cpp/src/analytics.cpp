#include "app.hpp"
#include <algorithm>

namespace analytics {

int median_power(const Store &state) {
    std::vector<int> powers;
    for (const auto &entry : state.nodes) {
        if (entry.second.learned) {
            powers.push_back(entry.second.power);
        }
    }
    std::sort(powers.begin(), powers.end());
    int size = static_cast<int>(powers.size());
    if (size == 0) {
        return 0;
    }
    if (size % 2 == 1) {
        return powers[size / 2];
    }
    return (powers[size / 2 - 1] + powers[size / 2]) / 2;
}

int average_power(const Store &state) {
    int learned = store::learned_count(state);
    if (learned == 0) {
        return 0;
    }
    long long total = 0;
    for (const auto &entry : state.nodes) {
        if (entry.second.learned) {
            total += entry.second.power;
        }
    }
    return static_cast<int>(total / learned);
}

long long score(const Store &state) {
    long long power = 0;
    for (const auto &entry : state.nodes) {
        if (entry.second.learned) {
            power += entry.second.power;
        }
    }
    long long used = store::used_points(state);
    long long denominator = used > 0 ? used : 1;
    return (power * 100) / denominator;
}

std::string report(const Store &state) {
    long long power = 0;
    for (const auto &entry : state.nodes) {
        if (entry.second.learned) {
            power += entry.second.power;
        }
    }
    int used = store::used_points(state);
    int remaining = state.total - used;
    return "STATS nodes=" + std::to_string(store::node_count(state)) +
           " learned=" + std::to_string(store::learned_count(state)) +
           " remaining=" + std::to_string(remaining) +
           " used=" + std::to_string(used) +
           " power=" + std::to_string(power) +
           " avg=" + std::to_string(average_power(state)) +
           " median=" + std::to_string(median_power(state)) +
           " score=" + std::to_string(score(state));
}

}
