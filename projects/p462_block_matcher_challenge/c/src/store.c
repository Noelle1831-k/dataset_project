#include "app.h"

void game_init(Game *game, int rows, int cols, int moves, int level, int seed) {
    memset(game, 0, sizeof(Game));
    game->rows = rows;
    game->cols = cols;
    game->moves = moves;
    game->level = level;
    game->seed = seed;
    game->target = 200 + level * 100;
    strcpy(game->status, "ACTIVE");
    int state = (seed * 131 + level * 17 + 24601) % 32768;
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            state = (state * 1103 + 12345) % 32768;
            int color = state % COLOR_COUNT;
            int attempts = 0;
            while (attempts < 5) {
                int horizontal = c >= 2 &&
                    game->board[r][c - 1] == color &&
                    game->board[r][c - 2] == color;
                int vertical = r >= 2 &&
                    game->board[r - 1][c] == color &&
                    game->board[r - 2][c] == color;
                if (!horizontal && !vertical) {
                    break;
                }
                color = (color + 1) % COLOR_COUNT;
                attempts += 1;
            }
            game->board[r][c] = color;
        }
    }
}

int in_bounds(const Game *game, int r, int c) {
    return r >= 0 && r < game->rows && c >= 0 && c < game->cols;
}

int get_cell(const Game *game, int r, int c) {
    return game->board[r][c];
}

void set_cell(Game *game, int r, int c, int color) {
    game->board[r][c] = color;
}

int is_active(const Game *game) {
    return strcmp(game->status, "ACTIVE") == 0;
}

const char *status_text(const Game *game) {
    if (strcmp(game->status, "WON") == 0) {
        return "WON";
    }
    if (strcmp(game->status, "LOST") == 0) {
        return "LOST";
    }
    return "ACTIVE";
}
