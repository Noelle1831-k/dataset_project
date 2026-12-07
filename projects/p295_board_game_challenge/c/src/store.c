#include "app.h"

int cell_cost(int r, int c, int scenario) {
    int seed = r * 7 + c * 11 + scenario * 13;
    return (seed % 9) + 1;
}

int start_energy(int scenario) {
    return 100 + scenario * 10;
}

int cell_count(const Board *board) {
    return board->rows * board->cols;
}

void init_board(Board *board, int scenario, int rows, int cols) {
    board->rows = rows;
    board->cols = cols;
    board->scenario = scenario;
    for (int r = 0; r < MAX_ROWS; r += 1) {
        for (int c = 0; c < MAX_COLS; c += 1) {
            board->cost[r][c] = 0;
            board->tok[r][c] = 0;
            board->vis[r][c] = 0;
        }
    }
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            board->cost[r][c] = cell_cost(r, c, scenario);
        }
    }
    board->pr = 0;
    board->pc = 0;
    board->energy = start_energy(scenario);
    board->turn = 0;
    board->score = 0;
    board->placed = 0;
    board->collected = 0;
    board->undos = 0;
    board->vis[0][0] = 1;
}

int visited_count(const Board *board) {
    int total = 0;
    for (int r = 0; r < board->rows; r += 1) {
        for (int c = 0; c < board->cols; c += 1) {
            if (board->vis[r][c] != 0) {
                total += 1;
            }
        }
    }
    return total;
}

int total_cost(const Board *board) {
    int total = 0;
    for (int r = 0; r < board->rows; r += 1) {
        for (int c = 0; c < board->cols; c += 1) {
            total += board->cost[r][c];
        }
    }
    return total;
}

int max_cost(const Board *board) {
    int best = 0;
    for (int r = 0; r < board->rows; r += 1) {
        for (int c = 0; c < board->cols; c += 1) {
            if (board->cost[r][c] > best) {
                best = board->cost[r][c];
            }
        }
    }
    return best;
}

void copy_state(Board *dst, const Board *src) {
    int r = 0;
    dst->rows = src->rows;
    dst->cols = src->cols;
    dst->scenario = src->scenario;
    while (r < MAX_ROWS) {
        for (int c = 0; c < MAX_COLS; c += 1) {
            dst->cost[r][c] = src->cost[r][c];
            dst->tok[r][c] = src->tok[r][c];
            dst->vis[r][c] = src->vis[r][c];
        }
        r += 1;
    }
    dst->pr = src->pr;
    dst->pc = src->pc;
    dst->energy = src->energy;
    dst->turn = src->turn;
    dst->score = src->score;
    dst->placed = src->placed;
    dst->collected = src->collected;
    dst->undos = src->undos;
}
