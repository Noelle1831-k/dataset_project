#include "app.hpp"

#include <algorithm>

namespace ranking {

std::vector<int> ranked_indices(const State &state) {
    std::vector<int> indices;
    for (size_t index = 0; index < state.players.size(); index += 1) {
        indices.push_back(static_cast<int>(index));
    }
    std::sort(indices.begin(), indices.end(), [&state](int left, int right) {
        if (state.players[left].total != state.players[right].total) {
            return state.players[left].total > state.players[right].total;
        }
        return state.players[left].name < state.players[right].name;
    });
    return indices;
}

int rank_of(const State &state, int index) {
    std::vector<int> order = ranked_indices(state);
    for (size_t position = 0; position < order.size(); position += 1) {
        if (order[position] == index) {
            return static_cast<int>(position) + 1;
        }
    }
    return 0;
}

int leader_index(const State &state) {
    std::vector<int> order = ranked_indices(state);
    if (order.empty()) {
        return -1;
    }
    return order[0];
}

std::vector<int> top_indices(const State &state, int limit) {
    std::vector<int> order = ranked_indices(state);
    if (limit >= static_cast<int>(order.size())) {
        return order;
    }
    order.resize(static_cast<size_t>(limit));
    return order;
}

}
