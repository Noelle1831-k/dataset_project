#include "common.hpp"

using namespace std;
using namespace engine;

i64 Stream::next_value() {
    state = (state * 75 + 74) % 65537;
    return state;
}

Board::Board(int board_size, int palette_size, i64 seed) {
    size = board_size;
    colors = palette_size;
    rng.state = seed;
    grid.assign(static_cast<size_t>(size * size), 0);
    for (int index_value = 0; index_value < size * size; ++index_value) {
        grid[static_cast<size_t>(index_value)] =
            static_cast<int>(rng.next_value() % colors);
    }
    stabilize();
}

Board Board::from_state(
    int board_size, int palette_size, i64 stream_state,
    const vector<int> &values) {
    Board board(board_size, palette_size, 1);
    board.grid = values;
    board.rng.state = stream_state;
    return board;
}

int Board::index(int row, int col) const {
    return row * size + col;
}

int Board::color_at(int row, int col) const {
    return grid[static_cast<size_t>(index(row, col))];
}

void Board::swap_cells(int r1, int c1, int r2, int c2) {
    const int first = index(r1, c1);
    const int second = index(r2, c2);
    const int held = grid[static_cast<size_t>(first)];
    grid[static_cast<size_t>(first)] = grid[static_cast<size_t>(second)];
    grid[static_cast<size_t>(second)] = held;
}

set<int> Board::find_matches() const {
    set<int> marked;
    for (int row = 0; row < size; ++row) {
        int start = 0;
        while (start < size) {
            int end = start;
            const int value = grid[static_cast<size_t>(row * size + start)];
            while (end + 1 < size &&
                   grid[static_cast<size_t>(row * size + end + 1)] == value) {
                ++end;
            }
            if (end - start + 1 >= MIN_RUN) {
                for (int col = start; col <= end; ++col) {
                    marked.insert(row * size + col);
                }
            }
            start = end + 1;
        }
    }
    for (int col = 0; col < size; ++col) {
        int start = 0;
        while (start < size) {
            int end = start;
            const int value = grid[static_cast<size_t>(start * size + col)];
            while (end + 1 < size &&
                   grid[static_cast<size_t>((end + 1) * size + col)] == value) {
                ++end;
            }
            if (end - start + 1 >= MIN_RUN) {
                for (int row = start; row <= end; ++row) {
                    marked.insert(row * size + col);
                }
            }
            start = end + 1;
        }
    }
    return marked;
}

void Board::collapse_and_refill(const set<int> &marked) {
    for (int col = 0; col < size; ++col) {
        int write_row = size - 1;
        for (int row = size - 1; row >= 0; --row) {
            const int position = row * size + col;
            if (marked.count(position) == 0) {
                grid[static_cast<size_t>(write_row * size + col)] =
                    grid[static_cast<size_t>(position)];
                --write_row;
            }
        }
        for (int row = write_row; row >= 0; --row) {
            grid[static_cast<size_t>(row * size + col)] =
                static_cast<int>(rng.next_value() % colors);
        }
    }
}

ResolveResult Board::resolve(bool scoring) {
    ResolveResult result;
    for (int cycle = 0; cycle < 64; ++cycle) {
        const set<int> marked = find_matches();
        if (marked.empty()) {
            break;
        }
        result.combo += 1;
        result.cleared += static_cast<i64>(marked.size());
        if (scoring) {
            result.gain += static_cast<i64>(marked.size()) * 10 * result.combo;
        }
        collapse_and_refill(marked);
    }
    return result;
}

void Board::stabilize() {
    resolve(false);
}

Board Board::clone() const {
    return Board::from_state(size, colors, rng.state, grid);
}
