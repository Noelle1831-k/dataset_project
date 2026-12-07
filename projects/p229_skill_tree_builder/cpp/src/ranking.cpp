#include "app.hpp"
#include <algorithm>

namespace ranking {

static bool better(const Node &left, const Node &right) {
    if (left.power != right.power) {
        return left.power > right.power;
    }
    if (left.cost != right.cost) {
        return left.cost < right.cost;
    }
    return left.id < right.id;
}

std::vector<Node> rank_learned(const Store &state, int limit) {
    std::vector<Node> ranked;
    for (const auto &entry : state.nodes) {
        if (entry.second.learned) {
            ranked.push_back(entry.second);
        }
    }
    std::sort(ranked.begin(), ranked.end(), better);
    if (limit < static_cast<int>(ranked.size())) {
        ranked.resize(limit);
    }
    return ranked;
}

int strongest_two(const Store &state) {
    std::vector<Node> ranked = rank_learned(state, 2);
    if (ranked.size() < 2) {
        return 0;
    }
    return ranked[0].power + ranked[1].power;
}

}
