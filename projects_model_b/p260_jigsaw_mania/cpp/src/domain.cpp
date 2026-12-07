#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

constexpr i64 kMinDifficulty = 1;
constexpr i64 kMaxDifficulty = 5;
constexpr i64 kMinPieces = 4;
constexpr i64 kMaxPieces = 1000;

Board::Board(string id, i64 diff, i64 count)
    : board_id(std::move(id)), difficulty(diff), pieces(count) {}

bool Board::complete() const {
    return placed >= pieces;
}

i64 Board::score() const {
    if (!complete()) {
        return 0;
    }
    const i64 base = pieces * 100 + difficulty * 50;
    const i64 penalty = elapsed * 2 + moves * 3 + hints * 25;
    return max<i64>(0, base - penalty);
}

i64 Board::progress_bp() const {
    if (pieces <= 0) {
        return 0;
    }
    const i64 numerator = placed * 10000;
    return numerator / pieces;  // Both values are non-negative: floor division.
}

Board make_board(const string& board_id, i64 difficulty, i64 pieces) {
    if (difficulty < kMinDifficulty || difficulty > kMaxDifficulty) {
        fail(Status::Range);
    }
    if (pieces < kMinPieces || pieces > kMaxPieces) {
        fail(Status::Range);
    }
    return Board(board_id, difficulty, pieces);
}

}  // namespace engine
