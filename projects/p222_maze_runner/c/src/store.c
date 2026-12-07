#include "app.h"

void game_init(Game *game) {
    memset(game, 0, sizeof(Game));
    game->level = 1;
    game->grid = NULL;
}

void game_free(Game *game) {
    free(game->grid);
    game->grid = NULL;
}

int game_index(const Game *game, int r, int c) {
    return r * game->cols + c;
}

bool game_in_bounds(const Game *game, int r, int c) {
    return r >= 0 && c >= 0 && r < game->rows && c < game->cols;
}

int game_cell(const Game *game, int r, int c) {
    if (!game_in_bounds(game, r, c)) {
        return CELL_WALL;
    }
    return game->grid[game_index(game, r, c)];
}

void game_put(Game *game, int r, int c, int kind) {
    if (game_in_bounds(game, r, c)) {
        game->grid[game_index(game, r, c)] = kind;
    }
}

void game_reset_level(Game *game, int rows, int cols) {
    size_t total = (size_t)(rows * cols);
    free(game->grid);
    game->grid = (int *)malloc(sizeof(int) * total);
    if (game->grid == NULL) {
        game->rows = 0;
        game->cols = 0;
        return;
    }
    game->rows = rows;
    game->cols = cols;
    for (size_t i = 0; i < total; i += 1) {
        game->grid[i] = CELL_OPEN;
    }
    game_put(game, rows - 1, cols - 1, CELL_EXIT);
    game->pr = 0;
    game->pc = 0;
    game->ticks = 0;
    game->moves = 0;
    game->blocked = 0;
    game->stars = 0;
    game->completed = false;
}

int game_count_stars(const Game *game) {
    int total = 0;
    int cells = game->rows * game->cols;
    for (int i = 0; i < cells; i += 1) {
        if (game->grid[i] == CELL_STAR) {
            total += 1;
        }
    }
    return total;
}

int *game_distances(const Game *game) {
    if (game->rows <= 0 || game->cols <= 0) {
        return NULL;
    }
    size_t total = (size_t)(game->rows * game->cols);
    int *field = (int *)malloc(sizeof(int) * total);
    int *queue = (int *)malloc(sizeof(int) * total);
    if (field == NULL || queue == NULL) {
        free(field);
        free(queue);
        return NULL;
    }
    for (size_t i = 0; i < total; i += 1) {
        field[i] = UNREACHABLE;
    }
    int start = game_index(game, game->pr, game->pc);
    field[start] = 0;
    queue[0] = start;
    int head = 0;
    int tail = 1;
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    while (head < tail) {
        int pos = queue[head];
        head += 1;
        int r = pos / game->cols;
        int c = pos % game->cols;
        int base = field[pos];
        for (int k = 0; k < 4; k += 1) {
            int nr = r + dr[k];
            int nc = c + dc[k];
            if (!game_in_bounds(game, nr, nc)) {
                continue;
            }
            int next = game_index(game, nr, nc);
            if (field[next] != UNREACHABLE || game->grid[next] == CELL_WALL) {
                continue;
            }
            field[next] = base + 1;
            queue[tail] = next;
            tail += 1;
        }
    }
    free(queue);
    return field;
}
