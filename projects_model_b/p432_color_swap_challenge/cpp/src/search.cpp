#include "common.hpp"

using namespace std;
using namespace engine;

vector<CellPos> engine::filterPositions(const Board& board, int color) {
    vector<CellPos> found;
    for (int y = 0; y < board.height; ++y) {
        for (int x = 0; x < board.width; ++x) {
            if (board.get(x, y) == color) {
                found.push_back(CellPos{x, y, color});
            }
        }
    }
    return found;
}

vector<ColorRank> engine::leaderboard(const Board& board, size_t limit) {
    vector<i64> counts(static_cast<size_t>(COLOR_COUNT), 0);
    for (int value : board.cells) {
        if (value >= 1 && value <= COLOR_COUNT) {
            ++counts[static_cast<size_t>(value - 1)];
        }
    }
    vector<ColorRank> ranked;
    for (int color = 1; color <= COLOR_COUNT; ++color) {
        if (counts[static_cast<size_t>(color - 1)] > 0) {
            ranked.push_back(ColorRank{color, counts[static_cast<size_t>(color - 1)]});
        }
    }
    std::sort(ranked.begin(), ranked.end(), [](const ColorRank& left, const ColorRank& right) {
        if (left.count != right.count) {
            return left.count > right.count;
        }
        return left.color < right.color;
    });
    if (ranked.size() > limit) {
        ranked.resize(limit);
    }
    return ranked;
}

vector<i64> engine::columnLoads(const Board& board) {
    vector<i64> loads;
    loads.reserve(static_cast<size_t>(board.width));
    for (int x = 0; x < board.width; ++x) {
        i64 occupied = 0;
        for (int y = 0; y < board.height; ++y) {
            if (board.get(x, y) != EMPTY_CELL) {
                ++occupied;
            }
        }
        loads.push_back(occupied);
    }
    return loads;
}
