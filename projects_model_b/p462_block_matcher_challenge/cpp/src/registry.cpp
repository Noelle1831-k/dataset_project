#include "common.hpp"

using namespace std;
using namespace engine;

void Repository::reset(int size, int colors, i64 moves, i64 goal, i64 seed) {
    board = make_unique<Board>(size, colors, seed);
    moves_left = moves;
    target = goal;
    score = 0;
    cleared = 0;
    max_combo = 0;
    status = STATUS_ACTIVE;
}

bool Repository::has_game() const {
    return board != nullptr;
}

bool Repository::in_bounds(int row, int col) const {
    return board != nullptr && row >= 0 && row < board->size &&
           col >= 0 && col < board->size;
}

bool Repository::adjacent(int r1, int c1, int r2, int c2) const {
    return abs(r1 - r2) + abs(c1 - c2) == 1;
}

void Repository::adopt_board(const Board &replacement) {
    board = make_unique<Board>(replacement);
}

Snapshot Repository::snapshot() const {
    Snapshot state;
    state.grid = board->grid;
    state.rng_state = board->rng.state;
    state.size = board->size;
    state.colors = board->colors;
    state.moves_left = moves_left;
    state.target = target;
    state.score = score;
    state.cleared = cleared;
    state.max_combo = max_combo;
    state.status = status;
    return state;
}

void Repository::restore(const Snapshot &state) {
    board = make_unique<Board>(
        Board::from_state(state.size, state.colors, state.rng_state, state.grid));
    moves_left = state.moves_left;
    target = state.target;
    score = state.score;
    cleared = state.cleared;
    max_combo = state.max_combo;
    status = state.status;
}

vector<i64> Repository::color_counts() const {
    vector<i64> counts(static_cast<size_t>(board->colors), 0);
    for (int value : board->grid) {
        counts[static_cast<size_t>(value)] += 1;
    }
    return counts;
}

vector<pair<int, int>> Repository::cells_for_color(int color) const {
    vector<pair<int, int>> cells;
    for (int row = 0; row < board->size; ++row) {
        for (int col = 0; col < board->size; ++col) {
            if (board->grid[static_cast<size_t>(row * board->size + col)] == color) {
                cells.emplace_back(row, col);
            }
        }
    }
    return cells;
}

SummaryState Repository::summary_state() const {
    SummaryState state;
    state.status = status;
    state.size = board->size;
    state.colors = board->colors;
    state.moves_left = moves_left;
    state.score = score;
    state.cleared = cleared;
    state.target = target;
    return state;
}
