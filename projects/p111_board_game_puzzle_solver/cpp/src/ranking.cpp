#include "app.hpp"

using namespace std;

void applyPress(vector<vector<int>> &grid, int rows, int cols, int r, int c) {
    static const int dr[5] = {0, -1, 1, 0, 0};
    static const int dc[5] = {0, 0, 0, -1, 1};
    for (int k = 0; k < 5; k += 1) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
            grid[nr][nc] = 1 - grid[nr][nc];
        }
    }
}

bool chase(const vector<vector<int>> &grid, int rows, int cols,
           int mask, vector<Cell> &presses) {
    presses.clear();
    vector<vector<int>> work = grid;
    for (int c = 0; c < cols; c += 1) {
        if ((mask >> c) & 1) {
            applyPress(work, rows, cols, 0, c);
            Cell cell;
            cell.r = 0;
            cell.c = c;
            presses.push_back(cell);
        }
    }
    for (int r = 0; r < rows - 1; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            if (work[r][c] == 1) {
                applyPress(work, rows, cols, r + 1, c);
                Cell cell;
                cell.r = r + 1;
                cell.c = c;
                presses.push_back(cell);
            }
        }
    }
    for (int c = 0; c < cols; c += 1) {
        if (work[rows - 1][c] == 1) {
            return false;
        }
    }
    return true;
}

static bool better(const vector<Cell> &candidate, const vector<Cell> &best) {
    if (candidate.size() != best.size()) {
        return candidate.size() < best.size();
    }
    for (size_t i = 0; i < candidate.size(); i += 1) {
        if (candidate[i].r != best[i].r) {
            return candidate[i].r < best[i].r;
        }
        if (candidate[i].c != best[i].c) {
            return candidate[i].c < best[i].c;
        }
    }
    return false;
}

vector<Cell> solveBoard(const Board &board, bool &found) {
    vector<vector<int>> grid;
    board.copyCells(grid);
    vector<Cell> best;
    bool haveBest = false;
    int limit = 1 << board.cols;
    for (int mask = 0; mask < limit; mask += 1) {
        vector<Cell> candidate;
        if (!chase(grid, board.rows, board.cols, mask, candidate)) {
            continue;
        }
        if (!haveBest || better(candidate, best)) {
            best = candidate;
            haveBest = true;
        }
    }
    found = haveBest;
    return best;
}

vector<string> solveReport(const Board &board) {
    bool found = false;
    vector<Cell> presses = solveBoard(board, found);
    vector<string> lines;
    if (!found) {
        lines.push_back("SOLVE NONE");
        return lines;
    }
    lines.push_back("SOLVE " + to_string(presses.size()));
    for (size_t i = 0; i < presses.size(); i += 1) {
        lines.push_back("PRESS " + to_string(presses[i].r) + " " + to_string(presses[i].c));
    }
    return lines;
}
