#include "common.hpp"

using namespace std;
using namespace engine;

Board::Board() : width(0), height(0), cells() {}

Board::Board(int w, int h, const vector<int>& values)
    : width(w), height(h), cells(values) {}

Board Board::clone() const {
    return Board(width, height, cells);
}

int Board::index(int x, int y) const {
    return y * width + x;
}

int Board::get(int x, int y) const {
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return EMPTY_CELL;
    }
    return cells[static_cast<size_t>(index(x, y))];
}

void Board::put(int x, int y, int value) {
    if (x >= 0 && y >= 0 && x < width && y < height) {
        cells[static_cast<size_t>(index(x, y))] = value;
    }
}

void Board::swapCells(int x1, int y1, int x2, int y2) {
    const int first = index(x1, y1);
    const int second = index(x2, y2);
    std::swap(cells[static_cast<size_t>(first)], cells[static_cast<size_t>(second)]);
}

BoardBuild engine::buildBoard(int width, int height, const vector<int>& values) {
    if (width < MIN_SIZE || width > MAX_SIZE || height < MIN_SIZE || height > MAX_SIZE) {
        return BoardBuild{Board(), false, "BAD_ARG"};
    }
    if (values.size() != static_cast<size_t>(width * height)) {
        return BoardBuild{Board(), false, "SYNTAX"};
    }
    for (int value : values) {
        if (value < 1 || value > COLOR_COUNT) {
            return BoardBuild{Board(), false, "BAD_ARG"};
        }
    }
    return BoardBuild{Board(width, height, values), true, ""};
}

vector<bool> engine::matchMask(const Board& board) {
    vector<bool> marked(static_cast<size_t>(board.width * board.height), false);
    for (int y = 0; y < board.height; ++y) {
        int x = 0;
        while (x < board.width) {
            const int value = board.get(x, y);
            int end = x + 1;
            while (end < board.width && board.get(end, y) == value) {
                ++end;
            }
            if (value != EMPTY_CELL && end - x >= 3) {
                for (int pos = x; pos < end; ++pos) {
                    marked[static_cast<size_t>(y * board.width + pos)] = true;
                }
            }
            x = end;
        }
    }
    for (int x = 0; x < board.width; ++x) {
        int y = 0;
        while (y < board.height) {
            const int value = board.get(x, y);
            int end = y + 1;
            while (end < board.height && board.get(x, end) == value) {
                ++end;
            }
            if (value != EMPTY_CELL && end - y >= 3) {
                for (int pos = y; pos < end; ++pos) {
                    marked[static_cast<size_t>(pos * board.width + x)] = true;
                }
            }
            y = end;
        }
    }
    return marked;
}

bool engine::hasMatch(const Board& board) {
    const vector<bool> marked = matchMask(board);
    return std::any_of(marked.begin(), marked.end(), [](bool hit) { return hit; });
}

int engine::clearMatches(Board& board) {
    const vector<bool> marked = matchMask(board);
    int removed = 0;
    for (size_t index = 0; index < marked.size(); ++index) {
        if (marked[index]) {
            board.cells[index] = EMPTY_CELL;
            ++removed;
        }
    }
    return removed;
}

void engine::applyGravity(Board& board) {
    for (int x = 0; x < board.width; ++x) {
        vector<int> kept;
        kept.reserve(static_cast<size_t>(board.height));
        for (int y = 0; y < board.height; ++y) {
            const int value = board.get(x, y);
            if (value != EMPTY_CELL) {
                kept.push_back(value);
            }
        }
        const int missing = board.height - static_cast<int>(kept.size());
        for (int y = 0; y < board.height; ++y) {
            board.put(x, y, y < missing ? EMPTY_CELL : kept[static_cast<size_t>(y - missing)]);
        }
    }
}
