#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> kPool = {"A", "B", "C", "D", "E", "F"};
const map<string, vector<pair<int, int>>> kShapes = {
    {"A", {{0, 0}, {0, 1}, {0, 2}, {0, 3}}},
    {"B", {{0, 0}, {0, 1}, {1, 0}, {1, 1}}},
    {"C", {{0, 0}, {0, 1}, {0, 2}, {1, 1}}},
    {"D", {{0, 0}, {1, 0}, {2, 0}, {2, 1}}},
    {"E", {{0, 0}, {0, 1}, {1, 1}, {1, 2}}},
    {"F", {{0, 0}, {0, 1}}},
};
}

const vector<string> &engine::shape_pool() {
    return kPool;
}

const vector<pair<int, int>> &engine::shape_cells(const string &shape) {
    return kShapes.at(shape);
}

Run engine::make_run(i64 id, i64 level, i64 target) {
    i64 cursor = (7 * id + 3 * level) % static_cast<i64>(kPool.size());
    Run run;
    run.id = id;
    run.level = level;
    run.target = target;
    for (i64 index = 0; index < 3; ++index) {
        run.hand.push_back(kPool[static_cast<size_t>(
            (cursor + index) % static_cast<i64>(kPool.size()))]);
    }
    run.next_index = cursor + 3;
    run.board.assign(static_cast<size_t>(kBoardSize),
                     vector<int>(static_cast<size_t>(kBoardSize), 0));
    return run;
}

bool engine::fits(const Run &run, const string &shape, i64 row, i64 col) {
    for (const auto &offset : shape_cells(shape)) {
        i64 r = row + offset.first;
        i64 c = col + offset.second;
        if (r < 0 || r >= kBoardSize || c < 0 || c >= kBoardSize) return false;
        if (run.board[static_cast<size_t>(r)][static_cast<size_t>(c)] != 0) return false;
    }
    return true;
}

bool engine::any_placement(const Run &run) {
    for (const string &shape : run.hand) {
        for (i64 row = 0; row < kBoardSize; ++row) {
            for (i64 col = 0; col < kBoardSize; ++col) {
                if (fits(run, shape, row, col)) return true;
            }
        }
    }
    return false;
}

int engine::clear_lines(Run &run) {
    vector<i64> rows;
    vector<i64> columns;
    for (i64 row = 0; row < kBoardSize; ++row) {
        bool full = true;
        for (i64 col = 0; col < kBoardSize; ++col) {
            if (run.board[static_cast<size_t>(row)][static_cast<size_t>(col)] == 0) {
                full = false;
                break;
            }
        }
        if (full) rows.push_back(row);
    }
    for (i64 col = 0; col < kBoardSize; ++col) {
        bool full = true;
        for (i64 row = 0; row < kBoardSize; ++row) {
            if (run.board[static_cast<size_t>(row)][static_cast<size_t>(col)] == 0) {
                full = false;
                break;
            }
        }
        if (full) columns.push_back(col);
    }
    for (i64 row : rows) {
        for (i64 col = 0; col < kBoardSize; ++col) {
            run.board[static_cast<size_t>(row)][static_cast<size_t>(col)] = 0;
        }
    }
    for (i64 col : columns) {
        for (i64 row = 0; row < kBoardSize; ++row) {
            run.board[static_cast<size_t>(row)][static_cast<size_t>(col)] = 0;
        }
    }
    return static_cast<int>(rows.size() + columns.size());
}

void engine::advance_hand(Run &run, i64 slot) {
    run.hand.erase(run.hand.begin() + slot);
    run.hand.push_back(kPool[static_cast<size_t>(
        run.next_index % static_cast<i64>(kPool.size()))]);
    ++run.next_index;
}
