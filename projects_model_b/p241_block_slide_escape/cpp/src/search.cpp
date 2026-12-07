#include "common.hpp"

namespace engine {
using namespace std;

vector<BlockView> filter_blocks(const Registry& registry,
                                const function<bool(int, int)>& predicate) {
    vector<BlockView> accepted;
    for (int block_id : registry.all_ids()) {
        Pos pos = registry.position(block_id);
        if (predicate(pos.first, pos.second)) {
            BlockView view;
            view.id = block_id;
            view.row = pos.first;
            view.col = pos.second;
            accepted.push_back(view);
        }
    }
    return accepted;
}

string cell_kind(const Board& board, const Registry& registry, int row, int col) {
    if (!in_bounds(board, row, col)) return "WALL";
    if (Pos(row, col) == board.player) return "PLAYER";
    if (registry.at(row, col) != 0) return "BLOCK";
    if (Pos(row, col) == board.exit_pos) return "EXIT";
    return "EMPTY";
}

vector<BlockView> sorted_blocks(const Registry& registry) {
    vector<BlockView> values = filter_blocks(registry, [](int, int) { return true; });
    sort(values.begin(), values.end(), [](const BlockView& left, const BlockView& right) {
        if (left.row != right.row) return left.row < right.row;
        if (left.col != right.col) return left.col < right.col;
        return left.id < right.id;
    });
    return values;
}

vector<BlockView> near_blocks(const Registry& registry, int row, int col,
                              int radius, int limit) {
    vector<BlockView> found = filter_blocks(registry,
        [row, col, radius](int r, int c) {
            return abs(r - row) + abs(c - col) <= radius;
        });
    for (BlockView& view : found) {
        view.distance = abs(view.row - row) + abs(view.col - col);
    }
    sort(found.begin(), found.end(), [](const BlockView& left, const BlockView& right) {
        if (left.distance != right.distance) return left.distance < right.distance;
        return left.id < right.id;
    });
    if (static_cast<int>(found.size()) > limit) {
        found.resize(static_cast<size_t>(limit));
    }
    return found;
}

vector<BlockView> top_blocks(const Registry& registry, const string& key, int limit) {
    vector<BlockView> values = filter_blocks(registry, [](int, int) { return true; });
    if (key == "col") {
        sort(values.begin(), values.end(), [](const BlockView& left, const BlockView& right) {
            if (left.col != right.col) return left.col < right.col;
            if (left.row != right.row) return left.row < right.row;
            return left.id < right.id;
        });
    } else {
        sort(values.begin(), values.end(), [](const BlockView& left, const BlockView& right) {
            if (left.row != right.row) return left.row < right.row;
            if (left.col != right.col) return left.col < right.col;
            return left.id < right.id;
        });
    }
    if (static_cast<int>(values.size()) > limit) {
        values.resize(static_cast<size_t>(limit));
    }
    return values;
}
}
