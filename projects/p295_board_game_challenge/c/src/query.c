#include "app.h"

void range_query(const Board *board, int r1, int c1, int r2, int c2,
                 char *out, size_t cap) {
    int top = r1;
    int bottom = r2;
    int left = c1;
    int right = c2;
    if (top > bottom) {
        top = r2;
        bottom = r1;
    }
    if (left > right) {
        left = c2;
        right = c1;
    }
    if (!in_board(board->rows, board->cols, top, left)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (!in_board(board->rows, board->cols, bottom, right)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    int cells = 0;
    int total = 0;
    int min_cost = 10;
    int max_cost_value = 0;
    int tokens = 0;
    int token_sum = 0;
    int visited = 0;
    for (int r = top; r <= bottom; r += 1) {
        for (int c = left; c <= right; c += 1) {
            cells += 1;
            int cost = board->cost[r][c];
            total += cost;
            if (cost < min_cost) {
                min_cost = cost;
            }
            if (cost > max_cost_value) {
                max_cost_value = cost;
            }
            if (board->tok[r][c] != 0) {
                tokens += 1;
                token_sum += board->tok[r][c];
            }
            if (board->vis[r][c] != 0) {
                visited += 1;
            }
        }
    }
    snprintf(out, cap, "OK QUERY %d %d %d %d %d %d %d", cells, total, min_cost,
             max_cost_value, tokens, token_sum, visited);
}

void shortest_path(const Board *board, int tr, int tc, char *out, size_t cap) {
    if (!in_board(board->rows, board->cols, tr, tc)) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    int rows = board->rows;
    int cols = board->cols;
    int count = rows * cols;
    int dist[MAX_ROWS * MAX_COLS];
    int hops[MAX_ROWS * MAX_COLS];
    int settled[MAX_ROWS * MAX_COLS];
    for (int i = 0; i < count; i += 1) {
        dist[i] = INF_COST;
        hops[i] = INF_COST;
        settled[i] = 0;
    }
    int start = board->pr * cols + board->pc;
    dist[start] = 0;
    hops[start] = 0;
    while (true) {
        int best = -1;
        int best_dist = INF_COST;
        int best_hops = INF_COST;
        for (int idx = 0; idx < count; idx += 1) {
            if (settled[idx] != 0) {
                continue;
            }
            if (dist[idx] < best_dist) {
                best = idx;
                best_dist = dist[idx];
                best_hops = hops[idx];
            } else if (dist[idx] == best_dist && hops[idx] < best_hops) {
                best = idx;
                best_hops = hops[idx];
            }
        }
        if (best < 0 || best_dist >= INF_COST) {
            break;
        }
        settled[best] = 1;
        int br = best / cols;
        int bc = best % cols;
        int step = 0;
        while (step < 4) {
            int nr = br;
            int nc = bc;
            if (step == 0) {
                nr -= 1;
            } else if (step == 1) {
                nr += 1;
            } else if (step == 2) {
                nc -= 1;
            } else {
                nc += 1;
            }
            step += 1;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                continue;
            }
            int nidx = nr * cols + nc;
            if (settled[nidx] != 0) {
                continue;
            }
            int candidate = best_dist + board->cost[nr][nc];
            int chop = best_hops + 1;
            if (candidate < dist[nidx] ||
                (candidate == dist[nidx] && chop < hops[nidx])) {
                dist[nidx] = candidate;
                hops[nidx] = chop;
            }
        }
    }
    int target = tr * cols + tc;
    if (dist[target] >= INF_COST) {
        snprintf(out, cap, "ERR UNREACHABLE");
        return;
    }
    int feasible = (dist[target] <= board->energy) ? 1 : 0;
    snprintf(out, cap, "OK PATH %d %d %d", dist[target], hops[target],
             feasible);
}
