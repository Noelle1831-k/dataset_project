#include "app.h"

static int check_cell(const Game *game, int row, int col) {
    return row >= 0 && row < game->n && col >= 0 && col < game->n;
}

int query_row(const Game *game, int row, char *line, size_t cap) {
    if (!check_cell(game, row, 0)) {
        return 0;
    }
    int used = snprintf(line, cap, "ROW %d", row);
    for (int col = 0; col < game->n; ++col) {
        if (used < (int)cap) {
            used += snprintf(line + used, cap - (size_t)used, " %d",
                             game->board[row][col]);
        }
    }
    return 1;
}

int query_col(const Game *game, int col, char *line, size_t cap) {
    if (!check_cell(game, 0, col)) {
        return 0;
    }
    int used = snprintf(line, cap, "COL %d", col);
    for (int row = 0; row < game->n; ++row) {
        if (used < (int)cap) {
            used += snprintf(line + used, cap - (size_t)used, " %d",
                             game->board[row][col]);
        }
    }
    return 1;
}

int query_cell(const Game *game, int row, int col, char *line, size_t cap) {
    if (!check_cell(game, row, col)) {
        return 0;
    }
    snprintf(line, cap, "CELL %d %d %d", row, col, game->board[row][col]);
    return 1;
}

int count_color(const Game *game, int color) {
    if (color < 0 || color >= game->colors) {
        return -1;
    }
    int total = 0;
    for (int row = 0; row < game->n; ++row) {
        for (int col = 0; col < game->n; ++col) {
            if (game->board[row][col] == color) {
                total += 1;
            }
        }
    }
    return total;
}

int find_color(const Game *game, int color, int *rows, int *cols, int cap) {
    if (color < 0 || color >= game->colors) {
        return -1;
    }
    int total = 0;
    for (int row = 0; row < game->n; ++row) {
        for (int col = 0; col < game->n; ++col) {
            if (game->board[row][col] == color && total < cap) {
                rows[total] = row;
                cols[total] = col;
                total += 1;
            }
        }
    }
    return total;
}
