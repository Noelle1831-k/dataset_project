#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

Registry::Registry(const GameState &state) : state_(state) {}

int Registry::cell(int x, int y) const {
    return state_.board[y][x];
}

i64 Registry::countColor(int color) const {
    i64 total = 0;
    for (const auto &row : state_.board) {
        for (int value : row) {
            if (value == color) total += 1;
        }
    }
    return total;
}

i64 Registry::cells() const {
    return static_cast<i64>(state_.width) * state_.height;
}

i64 Registry::basisPoints(i64 count) const {
    i64 total = cells();
    return total == 0 ? 0 : count * 10000 / total;
}

i64 Registry::clearedCount(int color) const {
    auto found = state_.cleared.find(color);
    return found == state_.cleared.end() ? 0 : found->second;
}

const GameState &Registry::state() const {
    return state_;
}

}  // namespace engine
