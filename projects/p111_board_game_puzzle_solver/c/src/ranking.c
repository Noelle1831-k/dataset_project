#include "app.h"

void apply_press(int grid[MAXR][MAXC], int rows, int cols, int r, int c) {
    static const int dr[5] = {0, -1, 1, 0, 0};
    static const int dc[5] = {0, 0, 0, -1, 1};
    int k;
    for (k = 0; k < 5; k += 1) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
            grid[nr][nc] = 1 - grid[nr][nc];
        }
    }
}

static void copy_grid(const int src[MAXR][MAXC], int dst[MAXR][MAXC],
                      int rows, int cols) {
    int r;
    int c;
    for (r = 0; r < rows; r += 1) {
        for (c = 0; c < cols; c += 1) {
            dst[r][c] = src[r][c];
        }
    }
}

static void push_press(PressList *list, int r, int c) {
    if (list->size < MAXR * MAXC) {
        list->items[list->size].r = r;
        list->items[list->size].c = c;
        list->size += 1;
    }
}

int chase(const int grid[MAXR][MAXC], int rows, int cols, int mask, PressList *out) {
    int work[MAXR][MAXC];
    int r;
    int c;
    out->size = 0;
    copy_grid(grid, work, rows, cols);
    for (c = 0; c < cols; c += 1) {
        if ((mask >> c) & 1) {
            apply_press(work, rows, cols, 0, c);
            push_press(out, 0, c);
        }
    }
    for (r = 0; r < rows - 1; r += 1) {
        for (c = 0; c < cols; c += 1) {
            if (work[r][c] == 1) {
                apply_press(work, rows, cols, r + 1, c);
                push_press(out, r + 1, c);
            }
        }
    }
    for (c = 0; c < cols; c += 1) {
        if (work[rows - 1][c] == 1) {
            return 0;
        }
    }
    return 1;
}

static int better(const PressList *candidate, const PressList *best) {
    int i;
    if (candidate->size != best->size) {
        return candidate->size < best->size;
    }
    for (i = 0; i < candidate->size; i += 1) {
        if (candidate->items[i].r != best->items[i].r) {
            return candidate->items[i].r < best->items[i].r;
        }
        if (candidate->items[i].c != best->items[i].c) {
            return candidate->items[i].c < best->items[i].c;
        }
    }
    return 0;
}

int solve_board(const Board *b, PressList *out) {
    PressList best;
    PressList candidate;
    int have_best = 0;
    int limit = 1 << b->cols;
    int mask;
    best.size = 0;
    for (mask = 0; mask < limit; mask += 1) {
        if (!chase(b->cell, b->rows, b->cols, mask, &candidate)) {
            continue;
        }
        if (!have_best || better(&candidate, &best)) {
            best = candidate;
            have_best = 1;
        }
    }
    *out = best;
    return have_best;
}
