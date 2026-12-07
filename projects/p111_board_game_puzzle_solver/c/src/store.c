#include "app.h"

int dims_ok(int rows, int cols) {
    if (rows < 1 || rows > MAXR) {
        return 0;
    }
    if (cols < 1 || cols > MAXC) {
        return 0;
    }
    return 1;
}

void board_init(Board *b, int rows, int cols) {
    int r;
    int c;
    b->rows = rows;
    b->cols = cols;
    b->active = 1;
    for (r = 0; r < MAXR; r += 1) {
        for (c = 0; c < MAXC; c += 1) {
            b->cell[r][c] = 0;
        }
    }
}

int board_inside(const Board *b, int r, int c) {
    if (r < 0 || r >= b->rows) {
        return 0;
    }
    if (c < 0 || c >= b->cols) {
        return 0;
    }
    return 1;
}

int board_get(const Board *b, int r, int c) {
    if (!board_inside(b, r, c)) {
        return -1;
    }
    return b->cell[r][c];
}

void board_put(Board *b, int r, int c, int value) {
    if (value == 0) {
        b->cell[r][c] = 0;
    } else {
        b->cell[r][c] = 1;
    }
}

void board_toggle(Board *b, int r, int c) {
    b->cell[r][c] = 1 - b->cell[r][c];
}

void board_press(Board *b, int r, int c) {
    static const int dr[5] = {0, -1, 1, 0, 0};
    static const int dc[5] = {0, 0, 0, -1, 1};
    int k;
    for (k = 0; k < 5; k += 1) {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (board_inside(b, nr, nc)) {
            board_toggle(b, nr, nc);
        }
    }
}

int board_on_count(const Board *b) {
    int total = 0;
    int r;
    int c;
    for (r = 0; r < b->rows; r += 1) {
        for (c = 0; c < b->cols; c += 1) {
            total += b->cell[r][c];
        }
    }
    return total;
}
