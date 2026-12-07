#include "app.hpp"

namespace {

const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

}  // namespace

std::string rangeQuery(const Board &board, int r1, int c1, int r2, int c2) {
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
    if (!inBoard(board.rows, board.cols, top, left)) {
        return "ERR RANGE";
    }
    if (!inBoard(board.rows, board.cols, bottom, right)) {
        return "ERR RANGE";
    }
    int cells = 0;
    int total = 0;
    int minCost = 10;
    int maxCostValue = 0;
    int tokens = 0;
    int tokenSum = 0;
    int visited = 0;
    for (int r = top; r <= bottom; r += 1) {
        for (int c = left; c <= right; c += 1) {
            cells += 1;
            int cost = board.cost[r][c];
            total += cost;
            if (cost < minCost) {
                minCost = cost;
            }
            if (cost > maxCostValue) {
                maxCostValue = cost;
            }
            if (board.tok[r][c] != 0) {
                tokens += 1;
                tokenSum += board.tok[r][c];
            }
            if (board.vis[r][c] != 0) {
                visited += 1;
            }
        }
    }
    return "OK QUERY " + std::to_string(cells) + " " + std::to_string(total) +
           " " + std::to_string(minCost) + " " + std::to_string(maxCostValue) +
           " " + std::to_string(tokens) + " " + std::to_string(tokenSum) + " " +
           std::to_string(visited);
}

std::string shortestPath(const Board &board, int tr, int tc) {
    if (!inBoard(board.rows, board.cols, tr, tc)) {
        return "ERR RANGE";
    }
    int rows = board.rows;
    int cols = board.cols;
    int count = rows * cols;
    int dist[MAX_ROWS * MAX_COLS];
    int hops[MAX_ROWS * MAX_COLS];
    int settled[MAX_ROWS * MAX_COLS];
    for (int i = 0; i < count; i += 1) {
        dist[i] = INF_COST;
        hops[i] = INF_COST;
        settled[i] = 0;
    }
    int start = board.pr * cols + board.pc;
    dist[start] = 0;
    hops[start] = 0;
    while (true) {
        int best = -1;
        int bestDist = INF_COST;
        int bestHops = INF_COST;
        for (int idx = 0; idx < count; idx += 1) {
            if (settled[idx] != 0) {
                continue;
            }
            if (dist[idx] < bestDist) {
                best = idx;
                bestDist = dist[idx];
                bestHops = hops[idx];
            } else if (dist[idx] == bestDist && hops[idx] < bestHops) {
                best = idx;
                bestHops = hops[idx];
            }
        }
        if (best < 0 || bestDist >= INF_COST) {
            break;
        }
        settled[best] = 1;
        int br = best / cols;
        int bc = best % cols;
        for (int k = 0; k < 4; k += 1) {
            int nr = br + DR[k];
            int nc = bc + DC[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) {
                continue;
            }
            int nidx = nr * cols + nc;
            if (settled[nidx] != 0) {
                continue;
            }
            int candidate = bestDist + board.cost[nr][nc];
            int chop = bestHops + 1;
            if (candidate < dist[nidx] ||
                (candidate == dist[nidx] && chop < hops[nidx])) {
                dist[nidx] = candidate;
                hops[nidx] = chop;
            }
        }
    }
    int target = tr * cols + tc;
    if (dist[target] >= INF_COST) {
        return "ERR UNREACHABLE";
    }
    int feasible = (dist[target] <= board.energy) ? 1 : 0;
    return "OK PATH " + std::to_string(dist[target]) + " " +
           std::to_string(hops[target]) + " " + std::to_string(feasible);
}
