#include "app.hpp"

#include <algorithm>
#include <iostream>

namespace {
int medianValue(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

bool betterCandidate(const Treasure &candidate, const Treasure &leader) {
    if (candidate.value != leader.value) {
        return candidate.value > leader.value;
    }
    if (candidate.weight != leader.weight) {
        return candidate.weight < leader.weight;
    }
    return candidate.id < leader.id;
}

int bestCollected(const State &state) {
    int best = -1;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (!state.collected[index]) {
            continue;
        }
        if (best < 0 || betterCandidate(TREASURES[index], TREASURES[best])) {
            best = index;
        }
    }
    return best;
}
}

void statsCommand(State &state) {
    std::vector<int> values;
    int weight_sum = 0;
    int value_sum = 0;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (state.collected[index]) {
            const Treasure &item = TREASURES[index];
            values.push_back(item.value);
            value_sum += item.value;
            weight_sum += item.weight;
        }
    }
    int count = static_cast<int>(values.size());
    int mean_value = count == 0 ? 0 : value_sum / count;
    int middle_value = medianValue(values);
    int best = bestCollected(state);
    std::string best_id = best < 0 ? "NONE" : TREASURES[best].id;
    std::cout << "STATS actions=" << state.ops
              << " undos=" << state.undos
              << " dives=" << state.dives
              << " scans=" << state.scans
              << " collected=" << count
              << " value=" << value_sum
              << " weight=" << weight_sum
              << " mean=" << mean_value
              << " median=" << middle_value
              << " top=" << best_id
              << " sites=" << visitedCount(state)
              << " oxygen=" << state.oxygen << "\n";
}
