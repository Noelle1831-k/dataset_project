#include "app.hpp"

#include <iostream>
#include <vector>

namespace {
bool comesBefore(const Treasure &left, const Treasure &right) {
    if (left.value != right.value) {
        return left.value > right.value;
    }
    if (left.weight != right.weight) {
        return left.weight < right.weight;
    }
    return left.id < right.id;
}

std::vector<int> orderedEligible(const State &state) {
    std::vector<int> ordered;
    for (int index = 0; index < TREASURE_COUNT; index += 1) {
        if (!state.revealed[index] || state.collected[index]) {
            continue;
        }
        std::size_t position = ordered.size();
        for (std::size_t scan = 0; scan < ordered.size(); scan += 1) {
            if (comesBefore(TREASURES[index], TREASURES[ordered[scan]])) {
                position = scan;
                break;
            }
        }
        ordered.insert(ordered.begin() + static_cast<std::ptrdiff_t>(position), index);
    }
    return ordered;
}
}

void rankCommand(State &state, int limit) {
    std::vector<int> eligible = orderedEligible(state);
    int shown = limit;
    if (shown > static_cast<int>(eligible.size())) {
        shown = static_cast<int>(eligible.size());
    }
    std::cout << "RANK " << shown << "\n";
    for (int position = 0; position < shown; position += 1) {
        const Treasure &item = TREASURES[eligible[position]];
        std::cout << position + 1 << " " << item.id << " "
                  << item.value << " " << item.weight << " "
                  << item.site << "\n";
    }
}
