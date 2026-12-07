#include "app.hpp"

int cellCost(int r, int c, int scenario) {
    int seed = r * 7 + c * 11 + scenario * 13;
    return (seed % 9) + 1;
}

int startEnergy(int scenario) {
    return 100 + scenario * 10;
}

int cellCount(const Board &board) {
    return board.rows * board.cols;
}

void initBoard(Board &board, int scenario, int rows, int cols) {
    board.rows = rows;
    board.cols = cols;
    board.scenario = scenario;
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            board.cost[r][c] = cellCost(r, c, scenario);
            board.tok[r][c] = 0;
            board.vis[r][c] = 0;
        }
    }
    for (int r = rows; r < MAX_ROWS; r += 1) {
        for (int c = 0; c < MAX_COLS; c += 1) {
            board.cost[r][c] = 0;
            board.tok[r][c] = 0;
            board.vis[r][c] = 0;
        }
    }
    board.pr = 0;
    board.pc = 0;
    board.energy = startEnergy(scenario);
    board.turn = 0;
    board.score = 0;
    board.placed = 0;
    board.collected = 0;
    board.undos = 0;
    board.vis[0][0] = 1;
}

int visitedCount(const Board &board) {
    int total = 0;
    for (int r = 0; r < board.rows; r += 1) {
        for (int c = 0; c < board.cols; c += 1) {
            if (board.vis[r][c] != 0) {
                total += 1;
            }
        }
    }
    return total;
}

int totalCost(const Board &board) {
    int total = 0;
    for (int r = 0; r < board.rows; r += 1) {
        for (int c = 0; c < board.cols; c += 1) {
            total += board.cost[r][c];
        }
    }
    return total;
}

int maxCost(const Board &board) {
    int best = 0;
    for (int r = 0; r < board.rows; r += 1) {
        for (int c = 0; c < board.cols; c += 1) {
            if (board.cost[r][c] > best) {
                best = board.cost[r][c];
            }
        }
    }
    return best;
}
