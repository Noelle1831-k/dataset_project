#include "app.h"

void game_init_empty(Game *game) {
    memset(game, 0, sizeof(Game));
}

void game_reset(Game *game, int rows, int cols) {
    int row = 0;
    int col = 0;
    game->rows = rows;
    game->cols = cols;
    game->initialized = 1;
    game->score = 0;
    game->moves = 0;
    game->adds = 0;
    game->links = 0;
    game->history_count = 0;
    for (row = 0; row < MAX_SIZE; row += 1) {
        for (col = 0; col < MAX_SIZE; col += 1) {
            game->board[row][col] = 0;
        }
    }
}

int game_inside(const Game *game, int row, int col) {
    return row >= 0 && row < game->rows && col >= 0 && col < game->cols;
}

int game_get(const Game *game, int row, int col) {
    if (!game_inside(game, row, col)) {
        return -1;
    }
    return game->board[row][col];
}

void game_set(Game *game, int row, int col, int value) {
    if (game_inside(game, row, col)) {
        game->board[row][col] = value;
    }
}

int game_filled(const Game *game) {
    int row = 0;
    int col = 0;
    int total = 0;
    for (row = 0; row < game->rows; row += 1) {
        for (col = 0; col < game->cols; col += 1) {
            if (game->board[row][col] != 0) {
                total += 1;
            }
        }
    }
    return total;
}

int game_empty(const Game *game) {
    return game->rows * game->cols - game_filled(game);
}

int game_color_count(const Game *game, int color) {
    int row = 0;
    int col = 0;
    int total = 0;
    for (row = 0; row < game->rows; row += 1) {
        for (col = 0; col < game->cols; col += 1) {
            if (game->board[row][col] == color) {
                total += 1;
            }
        }
    }
    return total;
}

int game_color_distinct(const Game *game) {
    int color = 0;
    int total = 0;
    for (color = 1; color <= 9; color += 1) {
        if (game_color_count(game, color) > 0) {
            total += 1;
        }
    }
    return total;
}

void game_snapshot(const Game *game, Snapshot *snap) {
    snap->rows = game->rows;
    snap->cols = game->cols;
    snap->score = game->score;
    snap->moves = game->moves;
    snap->adds = game->adds;
    snap->links = game->links;
    memcpy(snap->board, game->board, sizeof(game->board));
}

void game_restore(Game *game, const Snapshot *snap) {
    game->rows = snap->rows;
    game->cols = snap->cols;
    game->initialized = 1;
    game->score = snap->score;
    game->moves = snap->moves;
    game->adds = snap->adds;
    game->links = snap->links;
    memcpy(game->board, snap->board, sizeof(game->board));
}
