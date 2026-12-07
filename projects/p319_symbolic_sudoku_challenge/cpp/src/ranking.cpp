#include "app.hpp"

#include <algorithm>

using namespace std;

vector<RankedCell> ranked_empties(const vector<int> &cells) {
    vector<RankedCell> entries;
    for (int idx = 0; idx < CELLS; idx += 1) {
        if (cells[idx] == 0) {
            RankedCell entry;
            entry.idx = idx;
            entry.values = candidate_values(cells, idx);
            entry.count = static_cast<int>(entry.values.size());
            entries.push_back(entry);
        }
    }
    sort(entries.begin(), entries.end(), [](const RankedCell &left, const RankedCell &right) {
        if (left.count != right.count) {
            return left.count < right.count;
        }
        return left.idx < right.idx;
    });
    return entries;
}

static bool dfs(vector<int> &grid) {
    vector<RankedCell> entries = ranked_empties(grid);
    if (entries.empty()) {
        return true;
    }
    const RankedCell &best = entries[0];
    if (best.values.empty()) {
        return false;
    }
    for (int symbol : best.values) {
        grid[best.idx] = symbol;
        if (dfs(grid)) {
            return true;
        }
        grid[best.idx] = 0;
    }
    return false;
}

bool solve_cells(const vector<int> &cells, vector<int> &solved) {
    solved = cells;
    return dfs(solved);
}

bool best_hint(const Board &board, Hint &hint) {
    if (!board.ready) {
        return false;
    }
    vector<int> solved;
    if (!solve_cells(board.cells, solved)) {
        return false;
    }
    vector<RankedCell> entries = ranked_empties(board.cells);
    if (entries.empty()) {
        return false;
    }
    int idx = entries[0].idx;
    hint.row = idx / 9 + 1;
    hint.col = idx % 9 + 1;
    hint.symbol = solved[idx];
    return true;
}
