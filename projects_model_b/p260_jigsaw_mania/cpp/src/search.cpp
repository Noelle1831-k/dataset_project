#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool matches(const Board& board, const Filters& criteria) {
    if (criteria.difficulty && board.difficulty != *criteria.difficulty) {
        return false;
    }
    if (criteria.completed && board.complete() != *criteria.completed) {
        return false;
    }
    if (criteria.min_pieces && board.pieces < *criteria.min_pieces) {
        return false;
    }
    if (criteria.max_pieces && board.pieces > *criteria.max_pieces) {
        return false;
    }
    return true;
}

std::vector<const Board*> filter_boards(const Registry& registry,
                                        const Filters& criteria) {
    vector<const Board*> selected;
    for (const Board* board : registry.all_boards()) {
        if (matches(*board, criteria)) {
            selected.push_back(board);
        }
    }
    return selected;
}

std::vector<const Board*> leaderboard(const Registry& registry, i64 limit) {
    vector<const Board*> rows;
    for (const Board* board : registry.all_boards()) {
        if (board->complete()) {
            rows.push_back(board);
        }
    }
    sort(rows.begin(), rows.end(), [](const Board* left, const Board* right) {
        if (left->score() != right->score()) {
            return left->score() > right->score();
        }
        if (left->elapsed != right->elapsed) {
            return left->elapsed < right->elapsed;
        }
        if (left->moves != right->moves) {
            return left->moves < right->moves;
        }
        return left->board_id < right->board_id;
    });
    const size_t keep = min(rows.size(), static_cast<size_t>(limit));
    rows.resize(keep);
    return rows;
}

}  // namespace engine
