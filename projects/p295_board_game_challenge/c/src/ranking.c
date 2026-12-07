#include "app.h"

typedef struct {
    int r;
    int c;
    int cost;
} RankCell;

int compare_cells(int lr, int lc, int lcost, int rr, int rc, int rcost) {
    if (lcost != rcost) {
        return (lcost > rcost) ? -1 : 1;
    }
    if (lr != rr) {
        return (lr < rr) ? -1 : 1;
    }
    if (lc != rc) {
        return (lc < rc) ? -1 : 1;
    }
    return 0;
}

int clamp_rank(int k, int total) {
    return (k > total) ? total : k;
}

void rank_query(const Board *board, int k, char *out, size_t cap) {
    if (k < 1) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    RankCell cells[MAX_ROWS * MAX_COLS];
    int total = board->rows * board->cols;
    int n = 0;
    for (int r = 0; r < board->rows; r += 1) {
        for (int c = 0; c < board->cols; c += 1) {
            cells[n].r = r;
            cells[n].c = c;
            cells[n].cost = board->cost[r][c];
            n += 1;
        }
    }
    for (int i = 1; i < n; i += 1) {
        RankCell key = cells[i];
        int j = i - 1;
        while (j >= 0 && compare_cells(cells[j].r, cells[j].c, cells[j].cost,
                                       key.r, key.c, key.cost) > 0) {
            cells[j + 1] = cells[j];
            j -= 1;
        }
        cells[j + 1] = key;
    }
    int emit = clamp_rank(k, total);
    size_t used = 0;
    int written = snprintf(out, cap, "OK RANK %d", emit);
    if (written < 0) {
        return;
    }
    used = (size_t)written;
    for (int idx = 0; idx < emit && used < cap; idx += 1) {
        written = snprintf(out + used, cap - used, " %d %d %d", cells[idx].r,
                           cells[idx].c, cells[idx].cost);
        if (written < 0) {
            return;
        }
        used += (size_t)written;
    }
}
